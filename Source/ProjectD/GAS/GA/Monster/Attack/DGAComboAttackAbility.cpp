// Fill out your copyright notice in the Description page of Project Settings.


#include "DGAComboAttackAbility.h"
#include "ProjectD/DMonster.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GameplayEffect.h"
#include "ProjectD/DCharacter.h" 
#include "AbilitySystemBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"

UDGAComboAttackAbility::UDGAComboAttackAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
	
	FGameplayTagContainer InAbilityTags;
	InAbilityTags.AddTag(DTAG_ABILITY_ACTION_COMBOATTACK);
	SetAssetTags(InAbilityTags);
}

void UDGAComboAttackAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	ADMonster* Monster = Cast<ADMonster>(ActorInfo->AvatarActor.Get());
	if (!Monster)
	{
	   EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
	   return;
	}
	
	// 몽타주 재생 태스크
	UAbilityTask_PlayMontageAndWait* PlayMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage);
	PlayMontageTask->OnCompleted.AddDynamic(this, &UDGAComboAttackAbility::OnMontageCompleted);
	PlayMontageTask->OnBlendOut.AddDynamic(this, &UDGAComboAttackAbility::OnMontageCompleted);
	PlayMontageTask->OnInterrupted.AddDynamic(this, &UDGAComboAttackAbility::OnMontageInterrupted);
	PlayMontageTask->OnCancelled.AddDynamic(this, &UDGAComboAttackAbility::OnMontageInterrupted);
	PlayMontageTask->ReadyForActivation();
	
	// 피격 이벤트 대기 태스크는 유지
	UAbilityTask_WaitGameplayEvent* WaitHitTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, DTAG_EVENT_HIT_PLAYER, nullptr, false, true);
	WaitHitTask->EventReceived.AddDynamic(this, &UDGAComboAttackAbility::OnHitTargetEvent);
	WaitHitTask->ReadyForActivation();
}

void UDGAComboAttackAbility::OnHitTargetEvent(FGameplayEventData Payload)
{
	const TArray<AActor*> TargetActors = UAbilitySystemBlueprintLibrary::GetActorsFromTargetData(Payload.TargetData, 0);

	ADCharacter* SourceCharacter = Cast<ADCharacter>(GetActorInfo().AvatarActor);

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

		if (StatusEffectTag.IsValid())
		{
			SourceCharacter->GiveStatusEffect(TargetCharacter,StatusEffectTag, 1);
		}
		
		if (HitSound)
		{
			UGameplayStatics::PlaySoundAtLocation(
				GetWorld(),
				HitSound,
				TargetActor->GetActorLocation()
			);
		}
	}
}
void UDGAComboAttackAbility::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAComboAttackAbility::OnMontageInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}