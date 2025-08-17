// Fill out your copyright notice in the Description page of Project Settings.


#include "DGAParry.h"

#include "AbilitySystemComponent.h"
#include "DDataTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Tags/DPlayerTags.h"
#include "Tags/DGameplayCueTag.h"

UDGAParry::UDGAParry()
{
	InitTag(DTAG_ACTION_PARRY);

	ActivationOwnedTags.AddTag(DTAG_STATE_PARRYED);
}

void UDGAParry::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAParry::OnMontageCancelled()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UDGAParry::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	/**
	 *	1. 패링 애니메이션 재생
	 *	2. 패링 성공 효과 (스태미나 회복)
	 */

	UAbilityTask_PlayMontageAndWait* ATParryMontage = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None,
		ParryMontage, 1.2f, NAME_None, true);
	
	ATParryMontage->OnCompleted.AddDynamic(this, &UDGAParry::OnMontageCompleted);
	ATParryMontage->OnInterrupted.AddDynamic(this, &UDGAParry::OnMontageCancelled);
	ATParryMontage->OnCancelled.AddDynamic(this, &UDGAParry::OnMontageCancelled);
	ATParryMontage->ReadyForActivation();
	
	FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(StaminaInstantRecovery);
	EffectSpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_PERCENT, StaminaRecoveryPercent);

	auto ASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	ASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());

	// 패링 이펙트.
	
	ASC->ExecuteGameplayCue(DTAG_GC_PARRY);
}

void UDGAParry::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	
}
