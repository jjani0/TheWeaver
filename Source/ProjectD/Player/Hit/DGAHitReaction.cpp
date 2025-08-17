// Fill out your copyright notice in the Description page of Project Settings.
#include "Player/Hit/DGAHitReaction.h"

#include "AbilitySystemComponent.h"
#include "DTags.h"
#include "Player/DPlayer.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GAS/DAbilityTaskRotateTo.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Tags/DGameplayCueTag.h"

UDGAHitReaction::UDGAHitReaction()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	FGameplayTagContainer BlockedTags;
	BlockedTags.AddTag(DTAG_STATE_BUSY);
	ActivationBlockedTags = BlockedTags;
	CancelAbilitiesWithTag.AddTag(DTAG_STATE_BUSY);

	FGameplayTagContainer InAbilityTags;
	InAbilityTags.AddTag(DTAG_EVENT_HIT_TARGET);
	SetAssetTags(InAbilityTags);
}

void UDGAHitReaction::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo());
	if (!Player)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 공격자의 정보를 받아와 캐릭터를 회전
	const AActor* Instigator = TriggerEventData ? TriggerEventData->Instigator : nullptr;
	if (Instigator)
	{
		Player->SetRotationLookTarget(Instigator);
	}

	// 막기 상태를 판별하여 재생할 몽타주를 선택
	UAnimMontage* MontageToPlay = HitReactionMontage;
	if (Player->IsBlocking())
	{
		MontageToPlay = BlockHitReactionMontage;
		UAbilitySystemComponent* ASC = ActorInfo ? CurrentActorInfo->AbilitySystemComponent.Get() : nullptr;
		FGameplayCueParameters Params;
		Params.Location = Player->GetActorLocation() + (Player->GetActorForwardVector() * 50);
		Params.Location.Z += 100.f;
		Params.Normal = Player->GetActorRotation().Vector();
		ASC->ExecuteGameplayCue(DTAG_GC_BLOCKING, Params);
	}
	
	// 최종 선택된 피격 몽타주를 재생
	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, TEXT("HitReaction"), MontageToPlay);
	if (MontageTask)
	{
		MontageTask->OnCompleted.AddDynamic(this, &UDGAHitReaction::OnMontageCompleted);
		MontageTask->OnInterrupted.AddDynamic(this, &UDGAHitReaction::OnMontageInterrupted);
		MontageTask->OnCancelled.AddDynamic(this, &UDGAHitReaction::OnMontageInterrupted);

		MontageTask->ReadyForActivation();
	}
	else
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
	}
}

void UDGAHitReaction::CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility)
{
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

void UDGAHitReaction::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDGAHitReaction::OnMontageCompleted()
{
	// 몽타주가 성공적으로 끝나면 어빌리티를 종료
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAHitReaction::OnMontageInterrupted()
{
	// 몽타주가 중간에 중단되면 어빌리티를 종료
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}