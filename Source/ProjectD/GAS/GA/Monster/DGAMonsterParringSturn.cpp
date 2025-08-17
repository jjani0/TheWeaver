#include "DGAMonsterParringSturn.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "DTags.h"
#include "GameplayEffect.h"
#include "ProjectD/DMonster.h"
#include "ProjectD/DCharacter.h"
#include "AbilitySystemBlueprintLibrary.h"

UDGAMonsterParringSturn::UDGAMonsterParringSturn()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;

    FGameplayTagContainer InAbilityTags;
    InAbilityTags.AddTag(DTAG_ACTION_MONSTER_PARRINGSTUN);
    ActivationOwnedTags.AddTag(DTAG_STATE_PARRINGSTUNNED);
    SetAssetTags(InAbilityTags);

    FAbilityTriggerData TriggerData;
    TriggerData.TriggerTag = DTAG_EVENT_ATTACK_PARRIED;
    TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
    AbilityTriggers.Add(TriggerData);
}

void UDGAMonsterParringSturn::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    ADMonster* Monster = Cast<ADMonster>(ActorInfo->AvatarActor.Get());
    if (!Monster)
    {
        EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
        return;
    }
    UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
        this,
        NAME_None,
        ParriedAndCounterMontage
    );

    if (MontageTask)
    {
        MontageTask->OnCompleted.AddDynamic(this, &UDGAMonsterParringSturn::OnMontageCompleted);
        MontageTask->OnInterrupted.AddDynamic(this, &UDGAMonsterParringSturn::OnMontageCancelled);
        MontageTask->OnCancelled.AddDynamic(this, &UDGAMonsterParringSturn::OnMontageCancelled);
        MontageTask->ReadyForActivation();
    }
    else
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return; 
    }
    
    UAbilityTask_WaitGameplayEvent* WaitHitTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, DTAG_EVENT_HIT_PLAYER, nullptr, false, true);
    WaitHitTask->EventReceived.AddDynamic(this, &UDGAMonsterParringSturn::OnHitTargetEvent);
    WaitHitTask->ReadyForActivation();
}

void UDGAMonsterParringSturn::OnMontageCompleted()
{
    // 몽타주 재생이 완료되면 어빌리티 종료
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAMonsterParringSturn::OnMontageCancelled()
{
    // 몽타주가 취소/인터럽트되면 어빌리티 종료
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

// 공격 로직 함수
void UDGAMonsterParringSturn::OnHitTargetEvent(FGameplayEventData Payload)
{
    ADCharacter* SourceCharacter = Cast<ADCharacter>(GetActorInfo().AvatarActor);
    const TArray<AActor*> TargetActors = UAbilitySystemBlueprintLibrary::GetActorsFromTargetData(Payload.TargetData, 0);

    for (AActor* TargetActor : TargetActors)
    {
        ADCharacter* TargetCharacter = Cast<ADCharacter>(TargetActor);
        if (!TargetCharacter)
        {
            continue;
        }

        if (DamageEffect)
        {
            FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect, GetAbilityLevel());
            if (SpecHandle.IsValid())
            {
                SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, Damage);

                if (UAbilitySystemComponent* TargetASC = TargetCharacter->GetAbilitySystemComponent())
                {
                    TargetASC->ApplyGameplayEffectSpecToSelf(*(SpecHandle.Data.Get()));
                }
            }
        }

        if (StatusEffectTag.IsValid() && StatusEffectDuration > 0.f)
        {
            SourceCharacter->GiveStatusEffect(TargetCharacter, StatusEffectTag, 1);
        }
    }
}