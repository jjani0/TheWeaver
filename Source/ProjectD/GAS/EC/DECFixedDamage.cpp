// Fill out your copyright notice in the Description page of Project Settings.

#include "DECFixedDamage.h"
#include "DCharacterAttr.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "DLogger.h"
#include "DTags.h"
#include "ElementUtility.h"

void UDECFixedDamage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                                             FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{

	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);
	
	DLOG(TEXT("UDECFixedDamage Execute"));

	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	// Data.Percent 태그와 함께 넘어온 퍼센트 값 가져오기.
	float Percent = Spec.GetSetByCallerMagnitude(DTAG_DATA_PERCENT, true, 1);

	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

	if (SourceASC && TargetASC)
	{
		AActor* SourceActor = SourceASC->GetAvatarActor();
		AActor* TargetActor = TargetASC->GetAvatarActor();

		if (SourceActor && TargetActor)
		{
			// 타겟의 현재 최대체력 구하기.
			const float TargetMaxHP = TargetASC->GetNumericAttribute(UDCharacterAttr::GetMaxHealthAttribute());

			// 데미지 계산하기. ( + 속성 데미지 계산 필요)
			float FixedDamage = TargetMaxHP * (Percent / 100);
			float Multiplier = 1.f;

			// 상성에 따른 데미지 계수 구하기.
			FGameplayTagContainer AssetTags;
			Spec.GetAllAssetTags(AssetTags);
			FGameplayTag AttackElementTag = FElementUtility::GetFirstTagInCategory(&AssetTags, DTAG_FIVEELEMENT_CATEGORY);
			
			if (AttackElementTag.IsValid())
			{
				DLOG(TEXT("AttackElement: " + AttackElementTag.ToString()));

				// 태그 캡처
				const FGameplayTagContainer* SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
				const FGameplayTagContainer* TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	
				Multiplier = FElementUtility::GetElementalDamageMultiplier(AttackElementTag, TargetTags);

			}

			// 데미지 계산
			float FinalDamage = FixedDamage * Multiplier;

			OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
				UDCharacterAttr::GetDamageAttribute(), EGameplayModOp::Additive, FinalDamage));
		}
	}

}
