// Fill out your copyright notice in the Description page of Project Settings.


#include "DECStaminaRecoveryByPercent.h"
#include "AbilitySystemComponent.h"
#include "DCharacterAttr.h"
#include "Tags/DDataTags.h"

void UDECStaminaRecoveryByPercent::Execute_Implementation(
	const FGameplayEffectCustomExecutionParameters& ExecutionParams,
	FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	Super::Execute_Implementation(ExecutionParams, OutExecutionOutput);

	/*
	 *	타겟의 최대스태미나에서 일정 비율만큼 회복시켜줌. (Data.Percent로 (0~100) 퍼센트 전달됨)
	 *	
	 */
	
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	float RecoveryPercent = Spec.GetSetByCallerMagnitude(DTAG_DATA_PERCENT, true, 0);

	UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();

	if (TargetASC)
	{
		//AActor* SourceActor = SourceASC->GetAvatarActor();
		//AActor* TargetActor = TargetASC->GetAvatarActor();
		float StaminaAmount = 0;
		const float TargetMaxStamina = TargetASC->GetNumericAttribute(UDCharacterAttr::GetMaxStaminaAttribute());
		StaminaAmount = TargetMaxStamina * (RecoveryPercent / 100);
		
		OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
			UDCharacterAttr::GetStaminaAttribute(), EGameplayModOp::Additive, StaminaAmount));

	}

	
}
