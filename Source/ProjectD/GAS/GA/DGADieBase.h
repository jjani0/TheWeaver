#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DGADieBase.generated.h"

// 전방 선언
struct FGameplayEventData;
class UAnimMontage;
class UNiagaraSystem;

UCLASS()
class PROJECTD_API UDGADieBase : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UDGADieBase();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	UFUNCTION()
	void OnMontageEnded();
	
	UFUNCTION()
	void OnChangeMaterialTimerFinished();
	
	UFUNCTION()
	virtual void OnDelayEnd();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Montage")
	TObjectPtr<UAnimMontage> DeathMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Effects")
	TObjectPtr<UNiagaraSystem> DeathVFX;
	
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Effects", meta = (ToolTip = "어빌리티 시작 후 머티리얼 효과를 발동시키기까지 걸리는 시간(초)입니다."))
	float ChangeMaterialDelay = 0.5f;
	
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Effects", meta = (ToolTip = "머티리얼의 'Duration' 파라미터에 전달될 값입니다."))
	float DeathEffectDuration = 2.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Effects", meta = (ToolTip = "몽타주 종료 후 액터가 파괴되기까지 걸리는 시간(초)입니다."))
	float DestroyDelay = 1.0f;
};