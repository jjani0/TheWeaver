// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DCharacterAttrData.generated.h"

USTRUCT(BlueprintType)
struct FDCharacterAttrData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float Health; // 초기 체력은 MaxHealth와 같게 설정하는 경우가 많지만, 필요에 따라 분리 가능

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float Stamina; // 초기 스태미나는 MaxStamina와 같게 설정하는 경우가 많음

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float Attack;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float Defence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MoveSpeedRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float AttackSpeedRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float HealRate;

	// 필요에 따라 추가적인 어트리뷰트들을 여기에 정의합니다.

	FDCharacterAttrData()
		: MaxHealth(0.0f)
		, Health(0.0f)
		, MaxStamina(0.0f)
		, Stamina(0.0f)
		, Attack(0.0f)
		, Defence(0.0f)
		, MoveSpeedRate(1.0f)
		, AttackSpeedRate(1.0f)
		, HealRate(1.0f)
	{}
};