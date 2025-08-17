// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Hit/DGAKnockdown.h"
#include "DTags.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UDGAKnockdown::UDGAKnockdown()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	CancelAbilitiesWithTag.AddTag(DTAG_STATE_BUSY);
}

void UDGAKnockdown::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());

	if (!ASC || !KnockdownMontage || !Character)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 움직임 막기
	if (UCharacterMovementComponent* MoveComp = Character->GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}

	ASC->RemoveLooseGameplayTag(DTAG_STATE_KNOCKDOWN);
	ASC->AddLooseGameplayTag(DTAG_STATE_KNOCKINGDOWN);
	

	// 넘어지는 몽타주 재생
	UAbilityTask_PlayMontageAndWait* KnockdownTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, KnockdownMontage, 1.0f, FName("Knockdown"));
	if (KnockdownTask)
	{
		KnockdownTask->OnCompleted.AddDynamic(this, &UDGAKnockdown::OnKnockdownMontageCompleted);
		KnockdownTask->OnInterrupted.AddDynamic(this, &UDGAKnockdown::OnGetUpMontageCompleted);
		KnockdownTask->ReadyForActivation();
	}
	else
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
	}
}

void UDGAKnockdown::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (ACharacter* Character = Cast<ACharacter>(ActorInfo->AvatarActor.Get()))
	{
		if (UCharacterMovementComponent* MoveComp = Character->GetCharacterMovement())
		{
			MoveComp->SetMovementMode(MOVE_Walking);
		}
	}
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->RemoveLooseGameplayTag(DTAG_STATE_KNOCKINGDOWN);
		ASC->RemoveLooseGameplayTag(DTAG_STATE_ISDOWNED);
	}
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDGAKnockdown::OnKnockdownMontageCompleted()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if(ASC)
	{
		ASC->RemoveLooseGameplayTag(DTAG_STATE_KNOCKINGDOWN);
		ASC->AddLooseGameplayTag(DTAG_STATE_ISDOWNED);
	}

	UAbilityTask_WaitGameplayEvent* WaitInputTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, DTAG_ACTION_GETUPINPUT, nullptr, false, true);
	if(WaitInputTask)
	{
		WaitInputTask->EventReceived.AddDynamic(this, &UDGAKnockdown::OnGetUpInputEvent);
		WaitInputTask->ReadyForActivation();
	}
}

void UDGAKnockdown::OnGetUpMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAKnockdown::OnGetUpInputEvent(FGameplayEventData Payload)
{
	UAbilityTask_PlayMontageAndWait* GetUpTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, KnockdownMontage, 1.0f, FName("GetUp"));
	if (GetUpTask)
	{
		GetUpTask->OnCompleted.AddDynamic(this, &UDGAKnockdown::OnGetUpMontageCompleted);
		GetUpTask->OnInterrupted.AddDynamic(this, &UDGAKnockdown::OnGetUpMontageCompleted);
		GetUpTask->ReadyForActivation();
	}
	else
	{
		OnGetUpMontageCompleted();
	}
}

void UDGAKnockdown::OnDelayFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}