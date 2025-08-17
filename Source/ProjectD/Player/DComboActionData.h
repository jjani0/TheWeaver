// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DComboActionData.generated.h"

USTRUCT(BlueprintType)
struct FComboStepData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ComboStep")
	FName SectionName; // 해당 콤보 스텝의 몽타주 섹션 이름 (예: Attack1)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ComboStep")
	float PlayRate = 1.0f; // 해당 콤보 스텝의 애니메이션 재생 속도

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ComboStep")
	float EffectiveTime = 0.0f; // 해당 콤보 스텝의 유효 입력 시간 (초 단위)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ComboStep")
	float DamageMultiplier = 1.0f; // 해당 콤보 스텝의 공격력 배율
	
	
	// 기존 EffectiveFrameCount / FrameRate 에 해당
};

/**
 * 
 */
UCLASS()
class PROJECTD_API UDComboActionData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UDComboActionData();

	UPROPERTY(EditAnywhere, Category = "Combo Settings")
	FString MontageSectionNamePrefix = TEXT("ComboAttack");

	// UPROPERTY(EditAnywhere, Category = Name)
	// uint8 MaxComboCount;

	UPROPERTY(EditAnywhere, Category = "Combo Settings")
	float FrameRate = 30.0f;

	UPROPERTY(EditAnywhere, Category = "Combo Steps")
	TArray<FComboStepData> ComboSteps;

	// UPROPERTY(EditAnywhere, Category = ComboData)
	// TArray<float> EffectiveFrameCount;

	int32 GetMaxComboCount() const { return ComboSteps.Num(); }
};
