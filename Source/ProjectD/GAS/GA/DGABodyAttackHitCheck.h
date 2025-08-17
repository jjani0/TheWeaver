// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GA/DGameplayAbility.h"
#include "DGABodyAttackHitCheck.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGABodyAttackHitCheck : public UDGameplayAbility
{
	GENERATED_BODY()

public:
	UDGABodyAttackHitCheck();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	// 매 프레임 충돌 판정을 실행할 함수
	UFUNCTION()
	void TickTrace(float DeltaTime);

	// 실제 데미지와 이펙트를 적용하는 함수
	void ApplyDamageAndEffects(const FHitResult& HitResult);

	// 기본 데미지를 줄 게임플레이 이펙트 (SetByCaller 방식)
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	TSubclassOf<UGameplayEffect> DamageEffect;

	// 판정의 기준이 될 스켈레탈 메시의 소켓 이름
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	FName SocketToTrace = "KickSocket_R";
	
	// 판정 범위 (반지름)
	UPROPERTY(EditDefaultsOnly, Category = "Trace")
	float TraceRadius = 20.0f;

private:
	// 노티파이로부터 전달받은 데미지 배율
	float DamageMultiplier = 1.0f;

	// 한 번의 공격에 여러 번 맞지 않도록 피격된 액터를 기록
	TSet<TWeakObjectPtr<AActor>> HitActors;

	// 이전 프레임의 소켓 위치 (빠른 움직임 판정을 위해)
	FVector LastTraceLocation;
};
