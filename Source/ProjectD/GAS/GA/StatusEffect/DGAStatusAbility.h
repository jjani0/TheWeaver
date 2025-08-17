// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h"
#include "DGAStatusAbility.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAStatusAbility : public UDGameplayAbility
{
	GENERATED_BODY()

	void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	UAbilitySystemComponent* SourceASC;
	UAbilitySystemComponent* TargetASC;
	int32 EffectLevel;

	// UDGAStatusAbility를 상속받는 클래스에서 MakeSpecHandle을 재정의 해서 Spec에 데이터를 추가 할 수 있음.
	// 반드시 Super::MakeSpecHandle(Duration) 호출 해야함.
	
	virtual void PostActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData);

	void ActiveEffectDurationUpdate(TSubclassOf<UGameplayEffect> EffectClass, const FGameplayEffectSpecHandle& SpecHandle);
	void ActiveEffectOnlyOne(TSubclassOf<UGameplayEffect> EffectClass, const FGameplayEffectSpecHandle& SpecHandle);
	
public:
	UDGAStatusAbility();

};
