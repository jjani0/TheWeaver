#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "DAbilitySystemComponent.generated.h"

// CooldownDelegates 선언 (기존 코드에서 사용하고 있으므로 그대로 유지)
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCooldownDelegate, FGameplayTag, CooldownTag);

UCLASS()
class PROJECTD_API UDAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDAbilitySystemComponent();

	// BeginPlay 오버라이드
	virtual void BeginPlay() override;

	// TickComponent 오버라이드
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ASC 초기화 오버라이드
	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;

	// Cooldown 관련 델리게이트
	UPROPERTY(BlueprintAssignable, Category = "GAS|Cooldown")
	FCooldownDelegate CooldownDelegates;

	// 쿨다운 태그로 남은 시간 및 지속 시간 가져오기
	UFUNCTION(BlueprintCallable, Category = "GAS|Cooldown")
	bool GetCooldownTimeByTag(const FGameplayTag& CooldownTag, float& OutTimeRemaining, float& OutDuration);

protected:
	// GameplayEffect가 추가될 때 호출 (바인딩은 BeginPlay에서)
	void OnGameplayEffedAdded(UAbilitySystemComponent* ASC, const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle) const;

	virtual FGameplayEffectContextHandle MakeEffectContext() const override;
public:
	// --- 스테미나 재생 관련 변수 및 함수 ---
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Stamina Regen")
	float StaminaRegenDelay = 3.f; // 스테미나 재생 시작 딜레이 (초)

	UPROPERTY(EditDefaultsOnly, Category = "GAS|Stamina Regen")
	float StaminaRegenInterval = 0.1f; // 스테미나 재생 틱 간격 (초)

	UPROPERTY(EditDefaultsOnly, Category = "GAS|Stamina Regen")
	TSubclassOf<UGameplayEffect> StaminaRegenEffectClass; // 스테미나 재생에 사용할 GameplayEffect 클래스

	UFUNCTION(BlueprintCallable, Category = "GAS|Stamina Regen")
	void HandleStaminaConsumed(); // 스테미나가 소모되었을 때 호출

protected:
	// 스테미나 재생 딜레이 타이머 핸들 (스테미나 전용)
	FTimerHandle StaminaRegenDelayTimerHandle;
	// 스테미나 재생 틱 타이머 핸들 (스테미나 전용)
	FTimerHandle StaminaRegenTickTimerHandle;

	void BeginStaminaRegen(); // 스테미나 재생 틱 타이머 시작
	void ApplyStaminaRegen(); // 스테미나 재생 효과 적용
	void StopStaminaRegen();  // 스테미나 재생 중지


public:
	// --- 체력 재생 관련 변수 및 함수 ---
	UPROPERTY(EditDefaultsOnly, Category = "GAS|Health Regen")
	float HealthRegenDelay = 3.f; // 체력 재생 시작 딜레이 (초)

	UPROPERTY(EditDefaultsOnly, Category = "GAS|Health Regen")
	float HealthRegenInterval = 0.1f; // 체력 재생 틱 간격 (초)

	UPROPERTY(EditDefaultsOnly, Category = "GAS|Health Regen")
	TSubclassOf<UGameplayEffect> HealthRegenEffectClass; // 체력 재생에 사용할 GameplayEffect 클래스

	UPROPERTY(EditDefaultsOnly, Category = "GAS|Health Regen")
	TSubclassOf<UGameplayEffect> HealEffectClass; // 즉시 회복에 사용할 GameplayEffect 클래스

	UPROPERTY(EditDefaultsOnly, Category = "GAS|Health Regen")
	TSubclassOf<UGameplayEffect> MaxHealEffectClass;
	
	UFUNCTION(BlueprintCallable, Category = "GAS|Health Regen")
	void MaxHeal(); // 즉시 체력 회복
	
	UFUNCTION(BlueprintCallable, Category = "GAS|Health Regen")
	void Heal(float HealLevel); // 즉시 체력 회복

	UFUNCTION(BlueprintCallable, Category = "GAS|Health Regen")
	void StartHealthRegenDelayTimer(); // 체력 재생 딜레이 타이머 시작

protected:
	// 체력 재생 딜레이 타이머 핸들 (체력 전용)
	FTimerHandle HealthRegenDelayTimerHandle;
	// 체력 재생 틱 타이머 핸들 (체력 전용)
	FTimerHandle HealthRegenTickTimerHandle;

	void BeginHealthRegen(); // 체력 재생 틱 타이머 시작
	void ApplyHealthRegen(); // 체력 재생 효과 적용
	void StopHealthRegen();  // 체력 재생 중지
};