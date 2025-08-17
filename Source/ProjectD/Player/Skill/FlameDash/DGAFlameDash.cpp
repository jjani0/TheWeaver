// Fill out your copyright notice in the Description page of Project Settings.
#include "DGAFlameDash.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "DTags.h"
#include "DCharacter.h"
#include "DPlayer.h"
#include "DATFlameDash.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

void UDGAFlameDash::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// CommitAbility를 호출해줘야 코스트,쿨다운 적용됨
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	MoveTask = UDATFlameDash::CreateATFlameDash(this, TEXT("FlameDash"), 3.0f);
	MoveTask->OnFinishedDelegate.AddDynamic(this, &UDGAFlameDash::OnFinished);
	MoveTask->OnHitFinishedDelegate.AddDynamic(this, &UDGAFlameDash::OnHitFinished);
	
	MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		DashMontage,
		1.0f,
		NAME_None,
		true);
	MontageTask->OnCancelled.AddDynamic(this, &UDGAFlameDash::OnFinished);
	MontageTask->OnInterrupted.AddDynamic(this, &UDGAFlameDash::OnFinished);
	MontageTask->OnCompleted.AddDynamic(this, &UDGAFlameDash::OnFinished);

	MoveTask->ReadyForActivation();
	MontageTask->ReadyForActivation();
	
	// ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor);
	// if (Player)
	// {
	// 	// 플레이어의 카메라 Yaw 고정.
	// 	Player->SetLockYawCamera(true);
	// }

	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	SourceASC->AddGameplayCue(DTAG_GC_SKILL_FLAMEDASH);
}

void UDGAFlameDash::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (IsActive())
	{
		Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
		if (MoveTask->IsActive())
		{
			MoveTask->EndTask();
		}
		if (MontageTask->IsActive())
		{
			MontageTask->EndTask();
		}
	
		ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor);
		// if (Player)
		// {
		// 	Player->SetLockYawCamera(false);
		// }

		UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
		SourceASC->RemoveGameplayCue(DTAG_GC_SKILL_FLAMEDASH);
	}
}

void UDGAFlameDash::OnHitFinished(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	for (int32 i = 0; i < TargetDataHandle.Num(); ++i)
	{
		TSharedPtr<FGameplayAbilityTargetData> TargetData = TargetDataHandle.Data[i];
		if (!TargetData.IsValid())
			continue;

		// Actor 배열을 가져온다
		const TArray<TWeakObjectPtr<AActor>>& Targets = TargetData->GetActors();
		if (1 <= Targets.Num())
		{
			for (const TWeakObjectPtr<AActor>& WeakTarget : Targets)
			{
				if (!WeakTarget.IsValid())
					continue;

				AActor* TargetActor = WeakTarget.Get();
				if (ADCharacter* Character = Cast<ADCharacter>(TargetActor))
				{
					OnHitCharacter(Cast<ADCharacter>(Character), TargetData->GetHitResult());
				}
				else
				{
					OnHitWorld();
				}
			}
		}
		else
		{
			OnHitWorld();
		}
	}
	
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
}

void UDGAFlameDash::OnFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
}

void UDGAFlameDash::OnHitCharacter(ADCharacter* Target, const FHitResult* HitResult)
{
	if (IsValid(DamageEffect))
	{
		ADCharacter* SourceCharacter = Cast<ADCharacter>(GetAvatarActorFromActorInfo());

		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect, 1.0f);
		if (SpecHandle.IsValid())
		{
			float AttackDamage = Damage.GetValueAtLevel(GetAbilityLevel());
			SpecHandle.Data->AddDynamicAssetTag(DTAG_FIVEELEMENT_FIRE);
			// 히트 데미지 부여
			SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, AttackDamage);
			// 화상 상태이상과 레벨 부여
			SpecHandle.Data->AddDynamicAssetTag(DTAG_DEBUFF_BURN);
			SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_LEVEL, 1);
			Target->GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*(SpecHandle.Data.Get()));

			if (HitResult)
			{
				// 공격자가 내는 걸로?
				FGameplayCueParameters params;
				params.Location = HitResult->ImpactPoint;
				SourceCharacter->GetAbilitySystemComponent()->ExecuteGameplayCue(DTAG_GC_SKILL_FLAMEDASH_HIT, params);
			}
		}
	}
}

void UDGAFlameDash::OnHitWorld()
{
	ADCharacter* Character = CastChecked<ADCharacter>(GetOwningActorFromActorInfo());
	Character->GiveStatusEffect(Character,DTAG_DEBUFF_STURN, 1);	// 1초 스턴,
}

UDGAFlameDash::UDGAFlameDash()
{
	InitTag(DTAG_SKILL_FLAMEDASH);
	Damage = 30.f;
}
