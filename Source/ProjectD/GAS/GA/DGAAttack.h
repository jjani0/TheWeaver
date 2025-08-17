// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DGameplayAbility.h"
#include "DGAAttack.generated.h"

class ADPlayer;
class UDComboActionData;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAAttack : public UDGameplayAbility
{
	GENERATED_BODY()
public:
	UDGAAttack();

public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnCompleteCallback();

	UFUNCTION()
	void OnInterruptedCallback();

	FName GetNextSection();
	void StartComboTimer();
	void CheckComboInput();

protected:
	UPROPERTY()
	TObjectPtr<UDComboActionData> CurrentComboData;

	UPROPERTY()
	uint8 CurrentCombo = 0;

	UPROPERTY()
	bool HasNextComboInput = false;

	FTimerHandle ComboTimerHandle;

	// 마지막 콤보 공격인지 여부를 저장하는 변수 추가
	UPROPERTY(BlueprintReadOnly, Category = "Combo")
	bool bIsLastComboAttack = false;

	// 강제 콜리전
	//FGameplayAbilitySpecHandle HitCheckAbilityHandle;
};
