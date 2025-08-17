// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGADieBase.h"
#include "GameplayTagContainer.h"
#include "DGADieMonster.generated.h"

class UDSoulStoneSpawnSystem;

/**
 * 몬스터 사망 시 소울스톤을 스폰하는 기능을 추가한 GA 클래스입니다.
 */
UCLASS()
class PROJECTD_API UDGADieMonster : public UDGADieBase
{
	GENERATED_BODY()

public:
	UDGADieMonster();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Monster")
	int32 Grade;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Monster")
	FGameplayTag ElementType;
	
	virtual void OnDelayEnd() override;
};