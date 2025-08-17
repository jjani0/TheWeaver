// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "DSoulStoneSpawnSystem.generated.h"

class ADSoulStone;

/**
 * 
 */
UCLASS(Blueprintable)
class PROJECTD_API UDSoulStoneSpawnSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<ADSoulStone> SoulStoneClass;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

public:
	UDSoulStoneSpawnSystem();

	// 1~3까지의 등급에 따라 다른 갯수의 영혼석이 스폰됨.
	UFUNCTION(BlueprintCallable)
	void SpawnSoulStone(UPARAM(meta=(Categories="FiveElementType")) FGameplayTag ElementTag, const FVector& Location, int Grade = 1);
	
};