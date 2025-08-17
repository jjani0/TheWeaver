// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <ThirdParty/hlslcc/hlslcc/src/hlslcc_lib/compiler.h>

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameplayTagContainer.h"
#include "DSoulStoneManager.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDSoulStoneManager : public UObject
{
	GENERATED_BODY()


	UPROPERTY()
	TMap<FGameplayTag, int32> SoulStoneMap;

	bool IsValidElementType(FGameplayTag ElementType) const;
	INLINE APawn* GetOuterAvater();

public:
	UDSoulStoneManager();
	
	void AddSoulStone(FGameplayTag ElementType, int32 Amount);
	int32 GetSoulStoneCount(FGameplayTag ElementType) const;

	bool IsHaveSoulStone(FGameplayTag ElementType, int Amount) const;
	bool UseSoulStone(FGameplayTag ElementType, int Amount);
};
