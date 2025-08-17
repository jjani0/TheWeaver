// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DCombatInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDCombatInterface : public UInterface
{
	GENERATED_BODY()
};
class PROJECTD_API IDCombatInterface
{
	GENERATED_BODY()

public:
	// 무기 콜리전을 활성화하는 함수 선언
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void EnableWeaponCollision(FName SocketName);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void DisableWeaponCollision(FName SocketName);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void OnWeaponUnEquipped();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void OnWeaponEquipped();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void StartAttackTrace();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void StopAttackTrace();
	
	
};
