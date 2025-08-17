// Fill out your copyright notice in the Description page of Project Settings.

#include "DGAHitReact.h"
#include "DTags.h"
#include "DLogger.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "GameFramework/Character.h"
#include "AbilitySystemComponent.h"

UDGAHitReact::UDGAHitReact()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    
    FAbilityTriggerData TriggerData;
    TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
    TriggerData.TriggerTag = DTAG_EVENT_HIT_TARGET;
    AbilityTriggers.Add(TriggerData);
}

void UDGAHitReact::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    ACharacter* TargetCharacter = Cast<ACharacter>(ActorInfo->AvatarActor.Get());
    const AActor* InstigatorActor = nullptr;
    if (TriggerEventData && TriggerEventData->Instigator)
    {
        InstigatorActor = Cast<const AActor>(TriggerEventData->Instigator.Get());
    }
    
    if (TargetCharacter && InstigatorActor)
    {
        const FVector KnockbackDirection = (TargetCharacter->GetActorLocation() - InstigatorActor->GetActorLocation()).GetSafeNormal();
        const FVector LaunchVelocity = FVector(KnockbackDirection.X * HorizontalKnockbackForce,
                                                KnockbackDirection.Y * HorizontalKnockbackForce,
                                                VerticalKnockbackForce);
        TargetCharacter->LaunchCharacter(LaunchVelocity, true, true);
    }
    
    if (!HitReactMontage)
    {
       DLOG_ERROR(TEXT("Error: HitReactMontage is nullptr"));
       EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
       return;
    }
    
    UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
       this, NAME_None, HitReactMontage, 1.f, NAME_None, true);
    
    MontageTask->OnCompleted.AddDynamic(this, &UDGAHitReact::OnMontageCompleted);
    MontageTask->OnInterrupted.AddDynamic(this, &UDGAHitReact::OnMontageCancelled);
    MontageTask->OnCancelled.AddDynamic(this, &UDGAHitReact::OnMontageCancelled);
    
    MontageTask->ReadyForActivation();
}

void UDGAHitReact::OnMontageCompleted()
{
    // 어빌리티 정상 종료
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAHitReact::OnMontageCancelled()
{
    // 어빌리티 강제 종료
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}