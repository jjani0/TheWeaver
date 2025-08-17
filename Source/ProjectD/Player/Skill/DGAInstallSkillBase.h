// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DATInstallMagicCircle.h"
#include "DGameplayAbility.h"
#include "DGAInstallSkillBase.generated.h"

class AMagicCircleActor;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAInstallSkillBase : public UDGameplayAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Install Skill")
	UMaterialInterface* DecalMagicCircle;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	float Radius;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	float MaxDistance;

	UPROPERTY()
	UDATInstallMagicCircle* AT;

	UFUNCTION()
	virtual void OnConfirmedMagicCircle(const FVector& Location);

public:
	UDGAInstallSkillBase();
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
			const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	void ConfirmMagicCircle();
};
