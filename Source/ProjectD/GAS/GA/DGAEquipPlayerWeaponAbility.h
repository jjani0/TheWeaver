// // Fill out your copyright notice in the Description page of Project Settings.
//
// #pragma once
//
// #include "CoreMinimal.h"
// #include "GAS/GA/DGameplayAbility.h"
// #include "Player/DPlayerWeaponActor.h"
// #include "DGAEquipPlayerWeaponAbility.generated.h"
//
// /**
//  * 
//  */
// UCLASS()
// class PROJECTD_API UDGAEquipPlayerWeaponAbility : public UDGameplayAbility
// {
// 	GENERATED_BODY()
//
// public:
// 	UDGAEquipPlayerWeaponAbility();
//
// 	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
// 	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
//
// protected:
// 	
// 	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Right Hand")
// 	TSubclassOf<ADPlayerWeaponActor> RightHandWeaponClass;
// 	
// 	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Right Hand")
// 	FName RightHandSocketName;
//
// 	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Left Hand")
// 	TSubclassOf<ADPlayerWeaponActor> LeftHandWeaponClass;
//
// 	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Left Hand")
// 	FName LeftHandSocketName;
// };
