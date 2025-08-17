// Fill out your copyright notice in the Description page of Project Settings.


#include "DGASprint.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffectTypes.h"
#include "AbilitySystemComponent.h"
#include "Player/DPlayer.h"
#include "DLogger.h"
#include "Sprint/DATSprint.h"

UDGASprint::UDGASprint()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	FGameplayTagContainer SprintTag;
	SprintTag.AddTag(DTAG_ABILITY_SPRINT);
	SetAssetTags(SprintTag);
	
	// 스태미너가 고갈되면 발동 금지
	ActivationBlockedTags.AddTag(DTAG_STATE_STAMINAEXHAUSTED);
	CancelAbilitiesWithTag.AddTag(DTAG_STATE_STAMINAEXHAUSTED);
}

void UDGASprint::OnHasDirection()
{
	
	if (ActiveEffectHandle.IsValid() == false)
	{
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(StaminaCostEffectClass, 1.f);
		ActiveEffectHandle = ApplyGameplayEffectSpecToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, SpecHandle);
	}
	
}

void UDGASprint::OnNoneDirection()
{
	if (ActiveEffectHandle.IsValid())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
		{
			ASC->RemoveActiveGameplayEffect(ActiveEffectHandle);
			ActiveEffectHandle.Invalidate();
		}
	}
}

void UDGASprint::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                 const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!StaminaCostEffectClass)
	{
		DLOG_ERROR(TEXT("StaminaCostEffectClass is Invalid"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	CachedPlayer = Cast<ADPlayer>(GetAvatarActorFromActorInfo());
	if (!CachedPlayer)
	{
		DLOG_ERROR(TEXT("CachedPlayer is Invalid"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	UDATSprint* Task = UDATSprint::CreateATSprint(this, TEXT("SprintTask"));
	Task->OnHasDirection.AddDynamic(this, &UDGASprint::OnHasDirection);
	Task->OnNoneDirection.AddDynamic(this, &UDGASprint::OnNoneDirection);
	Task->ReadyForActivation();
	
}

void UDGASprint::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);
}

void UDGASprint::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputReleased(Handle, ActorInfo, ActivationInfo);
	CancelAbility(Handle, ActorInfo, ActivationInfo, true);
}

void UDGASprint::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	if (ActiveEffectHandle.IsValid())
	{
		if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
		{
			ASC->RemoveActiveGameplayEffect(ActiveEffectHandle);
			ActiveEffectHandle.Invalidate();
		}
	}
}

void UDGASprint::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->RegisterGameplayTagEvent(DTAG_STATE_STAMINAEXHAUSTED, EGameplayTagEventType::NewOrRemoved)
			.AddUObject(this, &UDGASprint::OnExhaustedTagChanged);
	}
}

void UDGASprint::OnExhaustedTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0) // 태그가 새로 부여됨 (스태미나 고갈)
	{
		UE_LOG(LogTemp, Warning, TEXT("▶ Sprint: 태그 이벤트 감지 → EndAbility() 호출"));
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
	}
}
