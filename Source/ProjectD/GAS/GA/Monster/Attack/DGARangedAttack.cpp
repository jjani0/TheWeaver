#include "DGARangedAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Pool/DProjectilePool.h"
#include "Pool/DProjectile.h"
#include "ProjectD/DMonster.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemComponent.h"
#include "DCharacterTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AI/DMonsterAIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UDGARangedAttack::UDGARangedAttack()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
    
    FGameplayTagContainer InAbilityTags;
    InAbilityTags.AddTag(DTAG_ABILITY_ACTION_RANGEDATTACK);
    SetAssetTags(InAbilityTags);
}

void UDGARangedAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
    
    UAbilityTask_PlayMontageAndWait* PlayMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage);
    if (!PlayMontageTask)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }
    PlayMontageTask->OnCompleted.AddDynamic(this, &UDGARangedAttack::OnMontageCompleted);
    PlayMontageTask->OnInterrupted.AddDynamic(this, &UDGARangedAttack::OnMontageInterrupted);
    PlayMontageTask->ReadyForActivation();
    
    UAbilityTask_WaitGameplayEvent* WaitEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, MuzzleFlashEventTag);
    if (WaitEventTask)
    {
        WaitEventTask->EventReceived.AddDynamic(this, &UDGARangedAttack::OnMuzzleFlashEvent);
        WaitEventTask->ReadyForActivation();
    }
}

void UDGARangedAttack::OnMuzzleFlashEvent(FGameplayEventData Payload)
{
    ADMonster* OwnerCharacter = Cast<ADMonster>(GetAvatarActorFromActorInfo());
    if (!OwnerCharacter)
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
        return;
    }
    
    AActor* TargetActor = nullptr;
    ADMonsterAIController* MonsterController = Cast<ADMonsterAIController>(OwnerCharacter->GetController());
    if (MonsterController)
    {
        UBlackboardComponent* BlackboardComp = MonsterController->GetBlackboardComponent();
        if (BlackboardComp)
        {
            TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(TEXT("TargetDPlayer")));
        }
    }
    
    if (!TargetActor)
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
        return;
    }
    
    if (!DProjectilePool)
    {
        DProjectilePool = Cast<ADProjectilePool>(UGameplayStatics::GetActorOfClass(GetWorld(), ADProjectilePool::StaticClass()));
        if (!DProjectilePool) return;
    }
    
    ADProjectile* Projectile = DProjectilePool->SpawnPooledProjectile(ProjectileType);
    if (Projectile)
    {
        FVector SpawnLocation = OwnerCharacter->GetMesh()->GetSocketLocation("MuzzleSocket");
        FRotator SpawnRotation = (TargetActor->GetActorLocation() - SpawnLocation).Rotation();

        Projectile->SetOwner(OwnerCharacter);
        Projectile->SetAbilityInfo(DamageEffect, Damage, StatusEffectTag, StatusEffectLevel);
        Projectile->SetHomingTarget(TargetActor);
        Projectile->Activate(SpawnLocation, SpawnRotation);
        
        FGameplayCueParameters CueParams;
        CueParams.Location = SpawnLocation;
        GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(FireCueTag, CueParams);
    }
    else
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
    }
}

void UDGARangedAttack::OnMontageCompleted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGARangedAttack::OnMontageInterrupted()
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}