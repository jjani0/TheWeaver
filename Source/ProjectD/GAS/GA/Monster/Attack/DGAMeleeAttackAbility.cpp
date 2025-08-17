#include "DGAMeleeAttackAbility.h"
#include "ProjectD/DMonster.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GameplayEffect.h"
#include "ProjectD/DCharacter.h" 
#include "AbilitySystemBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectD/Util/DLogger.h"

UDGAMeleeAttackAbility::UDGAMeleeAttackAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
	
	FGameplayTagContainer InAbilityTags;
	InAbilityTags.AddTag(DTAG_ABILITY_ACTION_MELEEATTACK);
	SetAssetTags(InAbilityTags);
}

void UDGAMeleeAttackAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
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
	PlayMontageTask->OnCompleted.AddDynamic(this, &UDGAMeleeAttackAbility::OnMontageCompleted);
	PlayMontageTask->OnBlendOut.AddDynamic(this, &UDGAMeleeAttackAbility::OnMontageCompleted);
	PlayMontageTask->OnInterrupted.AddDynamic(this, &UDGAMeleeAttackAbility::OnMontageInterrupted);
	PlayMontageTask->OnCancelled.AddDynamic(this, &UDGAMeleeAttackAbility::OnMontageInterrupted);
	PlayMontageTask->ReadyForActivation();
	
	// 피격 이벤트 대기 태스크는 유지
	UAbilityTask_WaitGameplayEvent* WaitHitTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, DTAG_EVENT_HIT_PLAYER, nullptr, false, true);
	WaitHitTask->EventReceived.AddDynamic(this, &UDGAMeleeAttackAbility::OnHitTargetEvent);
	WaitHitTask->ReadyForActivation();
}

void UDGAMeleeAttackAbility::OnHitTargetEvent(FGameplayEventData Payload)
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
			SourceCharacter->GiveStatusEffect(TargetCharacter,StatusEffectTag, 1);
			// TargetCharacter->ApplyStatusEffect(StatusEffectTag, GetOwningActorFromActorInfo(), StatusEffectDuration);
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


void UDGAMeleeAttackAbility::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UDGAMeleeAttackAbility::OnMontageInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}