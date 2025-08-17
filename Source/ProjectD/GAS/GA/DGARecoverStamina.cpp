// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GA/DGARecoverStamina.h"

#include "AbilitySystemComponent.h"

UDGARecoverStamina::UDGARecoverStamina()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	// Idle 상태일 때만 발동
	ActivationRequiredTags.AddTag(FGameplayTag::RequestGameplayTag("Character.State.IsIdle"));

	// 달리는 중이면 취소
	ActivationBlockedTags.AddTag(FGameplayTag::RequestGameplayTag("Ability.Sprint"));
}

void UDGARecoverStamina::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (StaminaRegenEffect)
	{
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(StaminaRegenEffect,1.f);
		ActiveHandle = ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, SpecHandle);
		UE_LOG(LogTemp, Warning, TEXT("RecoverStamina Activated: RegenEffect 적용"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("⚠StaminaRegenEffect 미설정"));
	}
}

void UDGARecoverStamina::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (ActiveHandle.IsValid())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
		{
			ASC->RemoveActiveGameplayEffect(ActiveHandle);
		}
		ActiveHandle.Invalidate();
		UE_LOG(LogTemp, Warning, TEXT("RecoverStamina Ended: RegenEffect 제거"));
	}
}
