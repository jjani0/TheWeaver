#pragma once

#include "CoreMinimal.h"
#include "DGameplayAbility.h"
#include "DGAAttackHitCheck.generated.h"

UCLASS()
class PROJECTD_API UDGAAttackHitCheck : public UDGameplayAbility
{
	GENERATED_BODY()

public:
	UDGAAttackHitCheck();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
    
protected:
	UFUNCTION()
	void AttackTraceTick(float DeltaTime);

	// 데미지와 이펙트를 실제 적용하는 함수
	void ApplyDamageAndEffects(const FHitResult& HitResult);

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> DamageEffect;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	float Damage;

	UPROPERTY()
	TSet<TWeakObjectPtr<AActor>> HitActors;
	TArray<FVector> TraceStartHistory;
	TArray<FVector> TraceMidHistory;
	TArray<FVector> TraceEndHistory;
	TArray<FVector> TraceThrustHistory;
	FTimerHandle AttackTraceTimerHandle;

	float DamageMultiplier = 1.0f;
};