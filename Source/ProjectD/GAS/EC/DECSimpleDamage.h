// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "DECSimpleDamage.generated.h"

class ADCharacter;
/**
 *  1. GE의 에셋태그 or 동적에셋태그에 ElementType카테고리의 오행타입 태그가 추가되어있어야함.
 *  2. GE의 Data에 SetSetByCallerMagnitude함수로 DTAG_DAMAGE: Damage가 추가 되어있어야함.
 *
 *  두가지 정보만 전달한다면 GE의 대상에게 타입 상성에 따른 데미지를 부여한다.
 */
UCLASS(BlueprintType)
class PROJECTD_API UDECSimpleDamage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()

	bool InvincibleCheck(UAbilitySystemComponent* TargetASC) const;
	float ApplyDamage(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const;
	void ApplyStatusEffect(const FGameplayEffectCustomExecutionParameters& ExecutionParams) const;
	bool IsBlocking(UAbilitySystemComponent* TargetASC) const;
public:
	virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

};
