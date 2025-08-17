// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GA/DGACrouch.h"
#include "DTags.h"
#include "DPlayer.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h" 
#include "GameFramework/CharacterMovementComponent.h"

UDGACrouch::UDGACrouch()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	FGameplayTagContainer Tags;
	Tags.AddTag(DTAG_STATE_ISCROUCHING);
	SetAssetTags(Tags);
	ActivationOwnedTags.AddTag(DTAG_STATE_ISCROUCHING);
}

bool UDGACrouch::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags,
	FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	UAbilitySystemComponent* PlayerASC = ActorInfo->AbilitySystemComponent.Get();
	if (!PlayerASC)
	{
		return false;
	}

	return true;
}
static int32 ActivateCount = 0;
static int32 EndCount = 0;

void UDGACrouch::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	ADPlayer* Player = CastChecked<ADPlayer>(ActorInfo->AvatarActor.Get());
	if (Player)
	{
		Player->Crouch();
	}

}

void UDGACrouch::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	UE_LOG(LogTemp, Warning, TEXT("EndAbility Called!"));
	ADPlayer* Player = CastChecked<ADPlayer>(ActorInfo->AvatarActor.Get());
	if (Player)
	{
		Player->UnCrouch();
	}

	if (ActorInfo->AbilitySystemComponent.IsValid())
	{
		bool bHasTag = ActorInfo->AbilitySystemComponent->HasMatchingGameplayTag(DTAG_STATE_ISCROUCHING);
		UE_LOG(LogTemp, Warning, TEXT("[Crouch EndAbility] Has Tag? %s"), bHasTag ? TEXT("TRUE") : TEXT("FALSE"));
	}
}

void UDGACrouch::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);
	// 입력 들어왔는데 앉은 상태면 앉기 취소x
	if (IsActive())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		
	}
}


