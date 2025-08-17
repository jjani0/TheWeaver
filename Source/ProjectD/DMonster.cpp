#include "DMonster.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UI/DMonsterStatusBar.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "DAbilitySystemComponent.h"
#include "GAS/GA/Monster/DGAEquipWeaponAbility.h"
#include "DStatusEffectComponent.h"
#include "Abilities/GameplayAbility.h"
#include "ProjectD/Player/DPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DWeaponActor.h"

ADMonster::ADMonster()
{
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    bUseControllerRotationYaw = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 480.f, 0.f); 
    GetCharacterMovement()->bUseControllerDesiredRotation = false;
    
    ASC = CreateDefaultSubobject<UDAbilitySystemComponent>(TEXT("ASC"));
    SEC = CreateDefaultSubobject<UDStatusEffectComponent>(TEXT("SEC"));

    CurrentWeaponLeft = nullptr;
    CurrentWeaponRight = nullptr;
    
    HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));
    HealthBarWidgetComponent->SetupAttachment(GetMesh(), TEXT("head"));
    HealthBarWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
    HealthBarWidgetComponent->SetVisibility(false);
    HealthBarWidgetComponent->SetDrawSize(FVector2D(120.f, 30.f));
    HealthBarWidgetComponent->SetPivot(FVector2D(0.5f, 1.0f));
}

bool ADMonster::CanBeTargeted_Implementation() const
{
   // 지금은.. 죽었을때만 false반환하면 될 듯?
   return true;
}

void ADMonster::BeginPlay()
{
    Super::BeginPlay();
    
    GetWorldTimerManager().SetTimer(
       UIUpdateTimerHandle, 
       this, 
       &ADMonster::UpdateUIVisibility, 
       0.2f, 
       true
    );
    
    if (HealthBarWidgetComponent)
    {
       if (UDMonsterStatusBar* StatusBar = Cast<UDMonsterStatusBar>(HealthBarWidgetComponent->GetUserWidgetObject()))
       {
          StatusBar->SetAbilitySystemComponent(this);
       }
    }
}

void ADMonster::UpdateUIVisibility()
{
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn || !HealthBarWidgetComponent) return;
    
    float MaxDrawDistance = 0.f;
    if (UDMonsterStatusBar* StatusBar = Cast<UDMonsterStatusBar>(HealthBarWidgetComponent->GetUserWidgetObject()))
    {
       MaxDrawDistance = StatusBar->MaxDrawDistance;
    }
    
    const float Distance = GetDistanceTo(PlayerPawn);
    const bool bIsWithinDrawDistance = MaxDrawDistance > 0.f && Distance <= MaxDrawDistance;
    
    bool bLineOfSightBlocked = true;
    if (bIsWithinDrawDistance)
    {
       APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
       if (PlayerController && PlayerController->PlayerCameraManager)
       {
         const FVector StartLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
         const FVector EndLocation = GetActorLocation() + FVector(0.f, 0.f, 200.f); 

         FHitResult HitResult;
         FCollisionQueryParams CollisionParams;
         CollisionParams.AddIgnoredActor(PlayerPawn);
         CollisionParams.AddIgnoredActor(this);
         bLineOfSightBlocked = GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, CollisionParams);
       }
    }
    
    const bool bShouldBeVisible = bIsWithinDrawDistance && !bLineOfSightBlocked;
    HealthBarWidgetComponent->SetVisibility(bShouldBeVisible);
}

void ADMonster::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    
    if (CurrentWeaponLeft)
    {
       CurrentWeaponLeft->SetOwner(this);
       CurrentWeaponLeft->OnWeaponHitTarget.BindUObject(this, &ADMonster::OnWeaponHit);
    }
    if (CurrentWeaponRight)
    {
       CurrentWeaponRight->SetOwner(this);
       CurrentWeaponRight->OnWeaponHitTarget.BindUObject(this, &ADMonster::OnWeaponHit);
    }
}

void ADMonster::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    
    if (HasAuthority())
    {
       ASC->InitAbilityActorInfo(this, this);
       InitializeAttributesFromDataTable();
       SEC->Initialize(ASC);
       if (ASC)
       {
          // --- [추가] 게임플레이 이벤트 리스너 등록 ---
          FGameplayTagContainer CollisionTags;
          CollisionTags.AddTag(DTAG_EVENT_COLLISION_ENABLE);
          CollisionTags.AddTag(DTAG_EVENT_COLLISION_DISABLE);
          ASC->AddGameplayEventTagContainerDelegate(CollisionTags, FGameplayEventTagMulticastDelegate::FDelegate::CreateUObject(this, &ADMonster::HandleWeaponCollisionEvent));
          // --- [추가 끝] ---

          for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
          {
             if (AbilityClass)
             {
                ASC->GiveAbility(FGameplayAbilitySpec(AbilityClass, 1, -1, this));
             }
          }
          for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
          {
             if (AbilityClass && AbilityClass->IsChildOf(UDGAEquipWeaponAbility::StaticClass()))
             {
                ASC->TryActivateAbilityByClass(AbilityClass);
             }
          }
          
          // --- [추가] 캐릭터가 Possess 된 후 초기 체력 회복 타이머 시작 ---
          if (ASC)
          {
             ASC->StartHealthRegenDelayTimer();
          }
          // --- [추가 끝] ---
       }
    }
}

void ADMonster::OnWeaponHit(AActor* HitActor)
{
   if (!HitActor || HitActor == this)
   {
      return;
   }
   
   UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor);
   
   ADPlayer* DPlayer = Cast<ADPlayer>(HitActor);
   if (DPlayer && TargetASC)
   {
      FGameplayEventData Payload;
      Payload.TargetData = UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(HitActor);
      Payload.Instigator = this;
      Payload.Target = HitActor;
      ASC->HandleGameplayEvent(DTAG_EVENT_HIT_PLAYER, &Payload);
   }
}

void ADMonster::HandleWeaponCollisionEvent(FGameplayTag MatchingTag, const FGameplayEventData* Payload)
{
    if (MatchingTag == DTAG_EVENT_COLLISION_ENABLE_LEFT)
    {
       if (CurrentWeaponLeft)
       {
          CurrentWeaponLeft->DWeaponEnableCollisionBox();
       }
    }
    else if (MatchingTag == DTAG_EVENT_COLLISION_ENABLE_RIGHT)
    {
       if (CurrentWeaponRight)
       {
          CurrentWeaponRight->DWeaponEnableCollisionBox();
       }
    }
    else if (MatchingTag == DTAG_EVENT_COLLISION_DISABLE_LEFT)
    {
       if (CurrentWeaponLeft)
       {
          CurrentWeaponLeft->DWeaponDisableCollisionBox();
       }
    }
    else if (MatchingTag == DTAG_EVENT_COLLISION_DISABLE_RIGHT)
    {
       if (CurrentWeaponRight)
       {
          CurrentWeaponRight->DWeaponDisableCollisionBox();
       }
    }
}