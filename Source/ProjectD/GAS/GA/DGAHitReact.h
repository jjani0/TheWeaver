// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DGAHitReact.generated.h"

class UAnimMontage;

UCLASS()
class PROJECTD_API UDGAHitReact : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UDGAHitReact();
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Montage")
	TObjectPtr<UAnimMontage> HitReactMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Knockback")
	float HorizontalKnockbackForce = 500.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Knockback")
	float VerticalKnockbackForce = 300.f;
	
	UFUNCTION()
	void OnMontageCompleted();
	
	UFUNCTION()
	void OnMontageCancelled();
};