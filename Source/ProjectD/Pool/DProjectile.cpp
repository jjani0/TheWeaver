#include "Pool/DProjectile.h"
#include "Pool/DProjectilePool.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "DDataTags.h" 
#include "DLogger.h"
#include "Kismet/GameplayStatics.h"


ADProjectile::ADProjectile()
{
    PrimaryActorTick.bCanEverTick = false;
    
    CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
    RootComponent = CollisionComponent;
    CollisionComponent->SetCollisionProfileName(TEXT("Projectile"));
    
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootComponent);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    
    DProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
    DProjectileMovementComponent->bRotationFollowsVelocity = true;
    DProjectileMovementComponent->ProjectileGravityScale = 0.f;
    
    DProjectileMovementComponent->bIsHomingProjectile = true;
    DProjectileMovementComponent->HomingAccelerationMagnitude = 3000.f;

    DProjectileMovementComponent->SetUpdatedComponent(CollisionComponent);
    CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &ADProjectile::OnOverlapBegin);
    
    MyProjectileType = DProjectileType::Bullet;
}

void ADProjectile::SetAbilityInfo(TSubclassOf<UGameplayEffect> InDamageEffectClass, float InDamage, FGameplayTag InStatusEffectTag, uint8 InStatusEffectLevel)
{
    DamageEffectClass = InDamageEffectClass;
    Damage = InDamage;
    StatusEffectTag = InStatusEffectTag;
    StatusEffectLevel = InStatusEffectLevel;
}

void ADProjectile::Activate(const FVector& Location, const FRotator& Rotation)
{
    bIsActive = true;
    SetActorLocationAndRotation(Location, Rotation);
    SetActorHiddenInGame(false);
    
    CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    
    if (AActor* MyOwner = GetOwner())
    {
        CollisionComponent->IgnoreActorWhenMoving(MyOwner, true);
    }
    
    DProjectileMovementComponent->Activate(true);
    DProjectileMovementComponent->Velocity = GetActorForwardVector() * DProjectileMovementComponent->InitialSpeed;
    
    GetWorld()->GetTimerManager().SetTimer(LifeSpanTimer, this, &ADProjectile::Deactivate, LifeSpan, false);
}

void ADProjectile::Deactivate()
{
    bIsActive = false;
    GetWorld()->GetTimerManager().ClearTimer(LifeSpanTimer);
    SetActorHiddenInGame(true);
    
    CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    
    DProjectileMovementComponent->Deactivate();
    DProjectileMovementComponent->Velocity = FVector::ZeroVector;

    DamageEffectClass = nullptr;
    Damage = 0.0f;
    
    if (Pool)
    {
        Pool->ReturnProjectileToPool(this);
    }
}

void ADProjectile::SetPool(ADProjectilePool* InPool)
{
    Pool = InPool;
}

bool ADProjectile::IsActive() const
{
    return bIsActive;
}

void ADProjectile::SetProjectileType(DProjectileType InType)
{
    MyProjectileType = InType;
}

DProjectileType ADProjectile::GetProjectileType() const
{
    return MyProjectileType;
}

void ADProjectile::SetHomingTarget(AActor* TargetActor)
{
    if (DProjectileMovementComponent && TargetActor)
    {
        DProjectileMovementComponent->HomingTargetComponent = TargetActor->GetRootComponent();

        HomingTarget = TargetActor;
    }
}
void ADProjectile::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    DLOG("Overlap");

    AActor* MyOwner = GetOwner();

    if (!OtherActor || OtherActor == this || OtherActor == MyOwner)
    {
        return;
    }

    if (!MyOwner)
    {
        Deactivate();
        return;
    }
    
    if (ImpactSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, GetActorLocation());
    }

    if (HomingTarget.IsValid() && OtherActor == HomingTarget.Get())
    {
        UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MyOwner);
        UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor);

        if (SourceASC && TargetASC && DamageEffectClass)
        {
            FGameplayEffectContextHandle EffectContext = SourceASC->MakeEffectContext();
            EffectContext.AddSourceObject(this);
            EffectContext.AddInstigator(MyOwner, MyOwner);

            FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, EffectContext);

            if (SpecHandle.IsValid())
            {
                SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, Damage);

                if (StatusEffectTag.IsValid())
                {
                    SpecHandle.Data->AddDynamicAssetTag(StatusEffectTag);
                    SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_LEVEL, StatusEffectLevel);
                }

                TargetASC->ApplyGameplayEffectSpecToSelf(*(SpecHandle.Data.Get()));
            }
        }
        Deactivate();
    }
    else if (!Cast<APawn>(OtherActor))
    {
        Deactivate();
    }
}