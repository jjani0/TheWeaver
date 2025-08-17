// // Fill out your copyright notice in the Description page of Project Settings.
//
// #pragma once
//
// #include "CoreMinimal.h"
// #include "Components/ActorComponent.h"
// #include "DPlayerWeaponManagerComponent.generated.h"
//
// UENUM(BlueprintType)
// enum class EWeaponEquipState : uint8
// {
// 	None,
// 	MeleeEquipped,
// 	MeleeUnequipped,
// 	RangedEquipped,
// 	RangedUnequipped
// };
//
// UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
// class PROJECTD_API UDPlayerWeaponManagerComponent : public UActorComponent
// {
// 	GENERATED_BODY()
//
// public:	
// 	UDPlayerWeaponManagerComponent();
//
// 	void InitializeWeaponManager(UAbilitySystemComponent* InASC);
//
// 	void SetWeaponState(EWeaponEquipState NewState);
// 	
// 	EWeaponEquipState GetWeaponState() const {return WeaponState;}
//
// 	// 현재 장착된 무기 타입 반환
// 	UFUNCTION(BlueprintCallable, Category = "Weapon")
// 	FGameplayTag GetCurrentEquippedWeaponType() const;
//
// 	// 마지막으로 장착했던 무기 타입 태그 반환
// 	UFUNCTION(BlueprintCallable, Category = "Weapon")
// 	FGameplayTag GetLastEquippedWeaponTypeTag() const {return GetLastEquippedWeaponTypeTag();}
// 	UFUNCTION(BlueprintCallable, Category = "Weapon")
// 	void SetLastEquippedWeaponTypeTag(FGameplayTag NewTage) {LastEquippedWeaponTypeTag = NewTag; }
//
// 	UFUNCTION(BlueprintCallable, Category = "Weapon")
// 	bool IsEquipped() const;
//
// 	UFUNCTION(BlueprintCallable, Category = "Weapon")
// 	bool IsUnEquipped() const;
// 	
// 	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
// 	class ADPlayerWeaponActor* MeleeWeaponInstance = nullptr;
// 	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
// 	class ADPlayerWeaponActor* RangedWeaponInstance = nullptr;
//
// 	// 플레이어 무기 장착 여부 확인
// 	UFUNCTION(BlueprintCallable, Category=Weapon)
// private:
// 	EWeaponEquipState WeaponState = EWeaponEquipState::None;
//
// 		
// };
