// Fill out your copyright notice in the Description page of Project Settings.


#include "DCharacter.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "DCharacterAttr.h"
#include "DAbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PoseableMeshComponent.h"
#include "Player/DPlayerMovementComponent.h"
#include "Physics/DCollision.h"
#include "Common/FiveElementType.h" // GetTag(EFiveElementType) 함수를 사용하기 위해 포함
#include "Engine/DataTable.h" // UDataTable 사용을 위해 포함

void ADCharacter::SetFiveElementType(EFiveElementType NewElementType)
{
    ElementType = NewElementType;
}

void ADCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
}

ADCharacter::ADCharacter(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer.SetDefaultSubobjectClass<UDPlayerMovementComponent>(ACharacter::CharacterMovementComponentName))
{

    PrimaryActorTick.bCanEverTick = true;

    BaseAttribute = CreateDefaultSubobject<UDCharacterAttr>(TEXT("BaseAttribute"));
    // Pawn
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;


    // Capsule
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
    GetCapsuleComponent()->SetCollisionProfileName(CPROFILE_DCAPSULE);

    // Movement
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
    GetCharacterMovement()->JumpZVelocity = 700.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = 500.f;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

    // Mesh
    GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -100.0f), FRotator(0.0f, -90.0f, 0.0f));
    GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);
    GetMesh()->SetCollisionProfileName(TEXT("NoCollision"));

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/EssentialAnimation/BowAndArrow/Demo/Mannequin/UE5_Mannequin/Meshes/SKM_Manny.SKM_Manny'"));
    if (CharacterMeshRef.Object)
    {
       GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }
    
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Script/Engine.AnimBlueprint'/Game/ProjectD/Animation/ABP_Player1.ABP_Player1_C'"));

    if (AnimInstanceClassRef.Class)
    {
       GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    ASC = nullptr;

    // 데이터 테이블 기본값 설정 (에디터에서 블루프린트 통해 설정 가능)
    // CharacterAttributeDataTable = nullptr; 
    // CharacterDataTableRowName = FName(TEXT("DefaultCharacter")); 
}

// Called when the game starts or when spawned
void ADCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (GetCapsuleComponent())
    {
       GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Ignore);
    }
}

// Called every frame
void ADCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ADCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

UAbilitySystemComponent* ADCharacter::GetAbilitySystemComponent() const
{
    return ASC;
}

void ADCharacter::GiveStatusEffect(AActor* Target, FGameplayTag Tag, int Level)
{
    if (!ASC)
    {
       UE_LOG(LogTemp, Error, TEXT("ADCharacter::GiveStatusEffect: ASC is null for %s"), *GetName());
       return;
    }

    FGameplayEventData EventData;
    EventData.Instigator = this;
    EventData.Target = Target;
    EventData.EventTag = Tag;
    EventData.EventMagnitude = Level;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, Tag, EventData);
    
}

void ADCharacter::ActiveGameplayAbility(FGameplayTag GATag)
{
    if (!ASC) return;
	
    UE_LOG(LogTemp, Log, TEXT("ActiveGameplayAbility: %s"), *GATag.ToString());
    if (false == ASC->HasMatchingGameplayTag(GATag))
    {
       FGameplayTagContainer GATagContainer;
       GATagContainer.AddTag(GATag);
       ASC->TryActivateAbilitiesByTag(GATagContainer);
    }
    else
    {
       UE_LOG(LogTemp, Warning, TEXT("Already Activated GameplayAbility: %s"), *GATag.ToString());
    }
}

bool ADCharacter::CanMove()
{
    FGameplayTagContainer TagsToCheck;
    TagsToCheck.AddTag(DTAG_DEBUFF_BINDING);
    TagsToCheck.AddTag(DTAG_DEBUFF_STURNING); 
    
    if (ASC)
    {
       if (false == ASC->HasAnyMatchingGameplayTags(TagsToCheck))
       {
          return true;
       }
    }

    return false;
}

bool ADCharacter::CanAttack()
{
    FGameplayTagContainer TagsToCheck;
    TagsToCheck.AddTag(DTAG_DEBUFF_STURNING); 
    
    if (ASC)
    {
       if (false == ASC->HasAnyMatchingGameplayTags(TagsToCheck))
       {
          return true;
       }
    }

    return false;
    
}

FGameplayTag ADCharacter::GetFiveElementTag()
{
    return GetTag(ElementType);
}

void ADCharacter::SpawnGhost()
{
    if (GhostTrailMaterial)
    {
       USkeletalMeshComponent* SourceMesh = GetMesh();
       if (!SourceMesh || !SourceMesh->GetSkinnedAsset()) return;

       UPoseableMeshComponent* GhostMesh = NewObject<UPoseableMeshComponent>(this);
       GhostMesh->RegisterComponent();
       GhostMesh->SetSkinnedAssetAndUpdate(SourceMesh->GetSkinnedAsset());
       GhostMesh->SetWorldTransform(SourceMesh->GetComponentTransform());
       GhostMesh->SetVisibility(true);
       GhostMesh->SetHiddenInGame(false);
       GhostMesh->bOwnerNoSee = false;
       GhostMesh->bOnlyOwnerSee = false;
       
       // 본 복사
       const int32 BoneCount = SourceMesh->GetNumBones();
       for (int32 i = 0; i < BoneCount; ++i)
       {
          const FName BoneName = SourceMesh->GetBoneName(i);
          FTransform BoneTransform = SourceMesh->GetSocketTransform(BoneName, ERelativeTransformSpace::RTS_World);
          GhostMesh->SetBoneTransformByName(BoneName, BoneTransform, EBoneSpaces::WorldSpace);
       }

       // 머티리얼 적용
       auto* DynMat = UMaterialInstanceDynamic::Create(GhostTrailMaterial, GhostMesh);
       if (DynMat)
       {
          DynMat->SetScalarParameterValue(TEXT("Opacity"), 0.5f);
          for (int32 i = 0; i < GhostMesh->GetNumMaterials(); ++i)
          {
             GhostMesh->SetMaterial(i, DynMat);
          }
       }
       
       // 제거 타이머
       FTimerHandle DestroyTimer;
       GetWorldTimerManager().SetTimer(DestroyTimer, FTimerDelegate::CreateLambda([GhostMesh]()
       {
          if (GhostMesh && GhostMesh->IsRegistered())
          {
             GhostMesh->DestroyComponent();
          }
       }), 1.f, false);
    }
}

void ADCharacter::ApplyHitStop(float NewPlayRate, float Duration)
{
	// 컴포넌트로 만들었으면 좋았을지
	if (false == GetWorld()->GetTimerManager().IsTimerActive(HitStopHandle))
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (!AnimInstance) return;
    
		// 현재 재생 중인 몽타주 가져오기
		UAnimMontage* CurrentMontage = AnimInstance->GetCurrentActiveMontage();
		if (!CurrentMontage || !AnimInstance->Montage_IsPlaying(CurrentMontage)) return;
    
		// 기존 속도 저장
		const float OriginalRate = AnimInstance->Montage_GetPlayRate(CurrentMontage);
    
		// 속도 조절
		AnimInstance->Montage_SetPlayRate(CurrentMontage, NewPlayRate);
    
		// 일정 시간 후 복원
		GetWorldTimerManager().SetTimer(HitStopHandle, [=]()
		{
		   if (AnimInstance->Montage_IsPlaying(CurrentMontage))
		   {
			  AnimInstance->Montage_SetPlayRate(CurrentMontage, OriginalRate); 
		   }
		}, Duration, false);
	}
   
}

void ADCharacter::SetDead()
{
    GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
    SetActorEnableCollision(false);
    // 추가적인 사망 애니메이션, 이펙트, UI 처리 등을 여기서 수행할 수 있습니다.
}

// 데이터 테이블에서 어트리뷰트를 초기화하는 함수
void ADCharacter::InitializeAttributesFromDataTable()
{
    if (!BaseAttribute)
    {
        UE_LOG(LogTemp, Error, TEXT("ADCharacter::InitializeAttributesFromDataTable: BaseAttribute is null."));
        return;
    }

    if (!CharacterAttributeDataTable)
    {
        UE_LOG(LogTemp, Warning, TEXT("ADCharacter::InitializeAttributesFromDataTable: CharacterAttributeDataTable is not set for %s. Using default attributes."), *GetName());
        return;
    }

    // 데이터 테이블에서 해당 RowName의 데이터를 찾습니다.
    // FDCharacterAttrData는 DCharacter.h에서 이미 포함되어 있으므로 여기에 다시 포함할 필요는 없습니다.
    FDCharacterAttrData* Data = CharacterAttributeDataTable->FindRow<FDCharacterAttrData>(CharacterDataTableRowName, TEXT("Character Attribute Data Lookup"));

    if (Data)
    {
        BaseAttribute->InitFromDataTable(*Data);
        UE_LOG(LogTemp, Log, TEXT("ADCharacter::InitializeAttributesFromDataTable: Attributes initialized for %s from row '%s'."), *GetName(), *CharacterDataTableRowName.ToString());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("ADCharacter::InitializeAttributesFromDataTable: Failed to find row '%s' in DataTable '%s' for %s. Using default attributes."), 
            *CharacterDataTableRowName.ToString(), *CharacterAttributeDataTable->GetName(), *GetName());
    }
}