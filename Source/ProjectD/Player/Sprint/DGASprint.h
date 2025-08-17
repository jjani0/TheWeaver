// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DPlayer.h"
#include "Abilities/GameplayAbility.h"
#include "DGASprint.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGASprint : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UDGASprint();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	TSubclassOf<UGameplayEffect> StaminaCostEffectClass;

	UPROPERTY()
	ADPlayer* CachedPlayer;

private:
	FActiveGameplayEffectHandle ActiveEffectHandle;

	UFUNCTION()
	void OnHasDirection();
	UFUNCTION()
	void OnNoneDirection();
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	UFUNCTION()
	void OnExhaustedTagChanged(const FGameplayTag Tag, int32 NewCount);
	
};
