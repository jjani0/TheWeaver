// Fill out your copyright notice in the Description page of Project Settings.

#include "DGABlock.h"

#include "AbilitySystemComponent.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "DPlayerMovementComponent.h"
#include "DPlayerTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "DPlayerMovementComponent.h"


UDGABlock::UDGABlock()
{
	InitTag(DTAG_ACTION_BLOCK);
	ActivationOwnedTags.AddTag(DTAG_STATE_ISBLOCKING);
}

void UDGABlock::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// CommitAbility를 호출해줘야 코스트,쿨다운 적용됨
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ASC->AddLooseGameplayTag(DTAG_STATE_INVINCIBLE_PARRYABLE);
	// 타이머로 일정 시간 후 태그 제거 예약

	GetWorld()->GetTimerManager().SetTimer(ParryTimerHandle, FTimerDelegate::CreateLambda([&]()
	{
		UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
		ASC->RemoveLooseGameplayTag(DTAG_STATE_INVINCIBLE_PARRYABLE);
	}), ParryTime, false);
}
	
void UDGABlock::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);
}

void UDGABlock::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputReleased(Handle, ActorInfo, ActivationInfo);
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UDGABlock::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                           const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (GetWorld()->GetTimerManager().IsTimerActive(ParryTimerHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(ParryTimerHandle);
	}

	// 태그 제거
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ASC->RemoveLooseGameplayTag(DTAG_STATE_INVINCIBLE_PARRYABLE);
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	
}

void UDGABlock::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->RegisterGameplayTagEvent(DTAG_STATE_STAMINAEXHAUSTED, EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &UDGABlock::OnExhaustedTagChanged);
	}
}

void UDGABlock::OnExhaustedTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0) // 태그가 새로 부여됨 (스태미나 고갈)
	{
		DLOG(TEXT("▶ Block: 태그 이벤트 감지 → EndAbility() 호출"));
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
	}
}