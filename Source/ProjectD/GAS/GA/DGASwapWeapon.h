// // Fill out your copyright notice in the Description page of Project Settings.
//
// #pragma once
//
// #include "CoreMinimal.h"
// #include "GAS/GA/DGameplayAbility.h"
// #include "DGASwapWeapon.generated.h"
//
// /**
//  * 
//  */
// UCLASS()
// class PROJECTD_API UDGASwapWeapon : public UDGameplayAbility
// {
// 	GENERATED_BODY()
// 	
// public:
// 	UDGASwapWeapon();
//
// 	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
// 	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
// 	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
//
// protected:
// 	UFUNCTION()
// 	void OnMontageCompleted();
// 	UFUNCTION()
// 	void OnMontageInterrupted();
// 	UFUNCTION()
// 	void OnMontageCancelled();
// 	UFUNCTION()
// 	void OnMontageBlendedOut();
//
// 	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Animation")
// 	TObjectPtr<UAnimMontage> SwapMontage; // 스왑 애니메이션 몽타주
//
// 	// 몽타주 태스크의 OnCompleted 델리게이트와 연결될 함수
// 	void PerformSwapLogic(); // 스왑 실제 로직을 담는 함수
// };
