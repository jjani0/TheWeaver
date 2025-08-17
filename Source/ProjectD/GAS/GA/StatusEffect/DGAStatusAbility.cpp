// Fill out your copyright notice in the Description page of Project Settings.

#include "DGAStatusAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "DTags.h"
#include "DLogger.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"

void UDGAStatusAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
										const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	SourceASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	TargetASC = nullptr;
	if (!TriggerEventData || !TriggerEventData->Target)
	{
		DLOG_ERROR(TEXT("UDGAStatusAbility::ActivateAbility TriggerEventData is nullptr"));
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}

	TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(const_cast<AActor*>(TriggerEventData->Target.Get()));
	if (!TargetASC)
	{
		DLOG_ERROR(TEXT("UDGAStatusAbility::ActivateAbility null Target"));
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}
	
	EffectLevel = FMath::Max(1, FMath::RoundToInt(TriggerEventData->EventMagnitude));

	PostActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
}

void UDGAStatusAbility::PostActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	// Override해서 사용, 예시
	
	/*
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(Effect, EffectLevel);
		if (!SpecHandle.IsValid())
		{
			DLOG_ERROR(TEXT("UDGAStatusAbility::ActiveEffect SpedHandle is invalid"));
			EndAbility();
			return;
		}
		
		ActiveEffect(SpecHandle);
		EndAbility();
	*/

	
}

void UDGAStatusAbility::ActiveEffectDurationUpdate(TSubclassOf<UGameplayEffect> EffectClass, const FGameplayEffectSpecHandle& SpecHandle)
{
	float NewDuration = SpecHandle.Data->GetDuration();
	
	FGameplayEffectQuery Query;
	Query.EffectDefinition = EffectClass; // UGE_MyBuff::StaticClass() 같은 GE 클래스
	
	// 활성화중인 GE가 있다면. TargetASC에 해당 디버프 남은 시간 체크. 하고 재적용.
	TArray<FActiveGameplayEffectHandle> Handles = TargetASC->GetActiveEffects(Query);
	if (0 < Handles.Num())
	{
		for (FActiveGameplayEffectHandle& Handle : Handles)
		{
			const FActiveGameplayEffect* ActiveEffect = TargetASC->GetActiveGameplayEffect(Handle);
			if (ActiveEffect)
			{
				float RemainingTime = ActiveEffect->GetTimeRemaining(GetWorld()->GetTimeSeconds());
				if (RemainingTime < NewDuration)
				{
					TargetASC->RemoveActiveGameplayEffect(Handle);
					SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
				}
			}
		}
	}
	else
	{
		// EffectClass로 활성화된 GE가 없다.
		SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
	}
}

void UDGAStatusAbility::ActiveEffectOnlyOne(TSubclassOf<UGameplayEffect> EffectClass,const FGameplayEffectSpecHandle& SpecHandle)
{
	FGameplayEffectQuery Query;
	Query.EffectDefinition = EffectClass; // UGE_MyBuff::StaticClass() 같은 GE 클래스
	
	// TargetASC에 해당 디버프 남은 시간 체크. 하고 재적용.
	TArray<FActiveGameplayEffectHandle> Handles = TargetASC->GetActiveEffects(Query);
	if (Handles.Num() == 0)
	{
		SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
	}
}

UDGAStatusAbility::UDGAStatusAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}
