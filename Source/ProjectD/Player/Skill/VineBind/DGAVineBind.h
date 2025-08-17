// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Skill/DGAInstallSkillBase.h"
#include "Particles/ParticleSystem.h"
#include "DGAVineBind.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAVineBind : public UDGAInstallSkillBase
{
	GENERATED_BODY()
	

protected:
	virtual void OnConfirmedMagicCircle(const FVector& Location) override;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> SimpleDamageGE;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	FScalableFloat Damage;
	
public:
	UDGAVineBind();

	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
};
