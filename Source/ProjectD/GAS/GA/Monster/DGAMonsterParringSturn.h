#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagContainer.h"
#include "DGAMonsterParringSturn.generated.h"

class UGameplayEffect;
class UAnimMontage;

UCLASS()
class PROJECTD_API UDGAMonsterParringSturn : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UDGAMonsterParringSturn();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Config")
	UAnimMontage* ParriedAndCounterMontage; // 몽타주 이름 변경
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Config")
	TSubclassOf<UGameplayEffect> DamageEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Config")
	float Damage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Config")
	FGameplayTag StatusEffectTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Config")
	float StatusEffectDuration;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	UFUNCTION()
	void OnMontageCompleted();

	UFUNCTION()
	void OnMontageCancelled();
	
	UFUNCTION()
	void OnHitTargetEvent(FGameplayEventData Payload);
};