#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h"
#include "DGAMeleeAttackAbility.generated.h"

class UGameplayEffect;
class UAnimMontage;

UCLASS()
class PROJECTD_API UDGAMeleeAttackAbility : public UDGameplayAbility
{
	GENERATED_BODY()

public:
	UDGAMeleeAttackAbility();
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	
	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true), Category ="Damage")
	TSubclassOf<UGameplayEffect> DamageEffect;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true), Category="Damage")
	float Damage;
	
	UPROPERTY(EditDefaultsOnly, Category = "StatusEffect")
	FGameplayTag StatusEffectTag;
	
	UPROPERTY(EditDefaultsOnly, Category = "StatusEffect")
	float StatusEffectDuration;

	UPROPERTY(EditDefaultsOnly, Category = "Montage")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "DGA | Sound")
	TObjectPtr<USoundBase> HitSound;
	
private:

	UFUNCTION() void OnMontageCompleted();
	UFUNCTION() void OnMontageInterrupted();
	UFUNCTION() void OnHitTargetEvent(FGameplayEventData Payload);
};