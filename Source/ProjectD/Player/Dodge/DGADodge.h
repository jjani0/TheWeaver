// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h"
#include "InputDirection.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "DGADodge.generated.h"

class UAnimMontage;

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGADodge : public UDGameplayAbility
{
	GENERATED_BODY()

protected:
	/** 방향별 회피 애니메이션 */
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> ForwardMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> ForwardRightMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> RightMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> BackwardRightMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> BackwardMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> BackwardLeftMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> LeftMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Montage")
	TObjectPtr<UAnimMontage> ForwardLeftMontage;

	/** 방향별 회피 애니메이션 */
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatForwardMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatForwardRightMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatRightMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatBackwardRightMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatBackwardMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatBackwardLeftMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatLeftMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Combat|Montage")
	TObjectPtr<UAnimMontage> CombatForwardLeftMontage;

	/** 방향별 구르기 애니메이션 */
	UPROPERTY(EditDefaultsOnly, Category = "Roll|Montage")
	TMap<EInputDirection, TObjectPtr<UAnimMontage>> RollMontageMap;

	UPROPERTY(EditDefaultsOnly, Category = "Roll|Montage")
	TMap<EInputDirection, TObjectPtr<UAnimMontage>> CombatRollMontageMap;
	
	// 퍼펙트 닷지 관련 프로퍼티
	FTimerHandle PerfectDodgeHandle;
	UPROPERTY(EditDefaultsOnly, Category = "Dodge|Perfect")
	float PerfectDodgeDuration;

	int ActiveCount;
	int EndCount;

public:
	UDGADodge();

	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UFUNCTION()
	void OnMontageCompleted();
	UFUNCTION()
	void OnMontageCancelled();
	UFUNCTION()
	void OnMontageBlendOutted();
	UFUNCTION()
	void OnMontageInterrupted();
	
	/** 방향에 따라 알맞은 몽타주 리턴 */
	UAnimMontage* GetDodgeMontageByDirection(EInputDirection Direction, bool IsCombat) const;
	UAnimMontage* GetRollMontageByDirection(EInputDirection Direction, bool IsCombat) const;
	
	void PlayFOVEffect(EInputDirection InputDirection);

};
