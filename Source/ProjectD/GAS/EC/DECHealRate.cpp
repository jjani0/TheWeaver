// Fill out your copyright notice in the Description page of Project Settings.

#include "DECHealRate.h"
#include "AbilitySystemComponent.h"
#include "DCharacterAttr.h"

UDECHealRate::UDECHealRate()
{
    RelevantAttributesToCapture.Add(FGameplayEffectAttributeCaptureDefinition(
        UDCharacterAttr::GetHealRateAttribute(),
        EGameplayEffectAttributeCaptureSource::Target,
        true 
    ));
    RelevantAttributesToCapture.Add(FGameplayEffectAttributeCaptureDefinition(
        UDCharacterAttr::GetHealthAttribute(),
        EGameplayEffectAttributeCaptureSource::Target,
        true
    ));
    RelevantAttributesToCapture.Add(FGameplayEffectAttributeCaptureDefinition(
        UDCharacterAttr::GetMaxHealthAttribute(),
        EGameplayEffectAttributeCaptureSource::Target,
        true
    ));
}

void UDECHealRate::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
                               FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
    UAbilitySystemComponent* TargetASC = ExecutionParams.GetTargetAbilitySystemComponent();
    
    const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

    FAggregatorEvaluateParameters EvaluateParameters;
    EvaluateParameters.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
    EvaluateParameters.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
    
    float BaseHealRate = 0.f;
    ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
        RelevantAttributesToCapture[0],
        EvaluateParameters,
        BaseHealRate
    );

    // 현재 Health 어트리뷰트 값 캡처
    float CurrentHealth = 0.f;
    ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
        RelevantAttributesToCapture[1],
        EvaluateParameters,
        CurrentHealth
    );

    // MaxHealth 어트리뷰트 값 캡처
    float MaxHealth = 0.f;
    ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(
        RelevantAttributesToCapture[2],
        EvaluateParameters,
        MaxHealth
    );
    
    float HealingAmount = BaseHealRate;
    float ActualHealingApplied = FMath::Min(HealingAmount, MaxHealth - CurrentHealth);
    
    if (ActualHealingApplied > KINDA_SMALL_NUMBER && CurrentHealth < MaxHealth)
    {
        OutExecutionOutput.AddOutputModifier(FGameplayModifierEvaluatedData(
            UDCharacterAttr::GetHealthAttribute(),
            EGameplayModOp::Additive,
            ActualHealingApplied 
        ));
    }
}