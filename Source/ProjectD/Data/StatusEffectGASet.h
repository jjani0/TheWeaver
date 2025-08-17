// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "StatusEffectGASet.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class PROJECTD_API UStatusEffectGASet : public UDataAsset
{
	GENERATED_BODY()

public:
	// Ability 클래스들을 배열로 보관
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities")
	TArray<TSubclassOf<class UGameplayAbility>> Abilities;
	
};