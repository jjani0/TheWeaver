// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FiveElementType.h"
#include "SkillData.generated.h"

UENUM(BlueprintType)
enum class ESkillType : uint8
{
	Default,
	BaseSkill,
	BaseSkillDodge,
	BaseSkillDefend,
	SpecialSkill,
	None
};


USTRUCT(BlueprintType)
struct FSkillData: public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SkillID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite ,meta=(Categories="Character.Skill"))
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite ,meta=(Categories="Cooldown"))
	FGameplayTag CooldownTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString NameKor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString NameEng;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESkillType SkillType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EFiveElementType Type5;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Stemina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Cooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NumValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RateValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> StatusEffectID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 LevelForDetected;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 QuestID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SoulNeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SkillPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> BlockedBy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> Block;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* SkillThumbNail;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText DescriptionKor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText DescriptionEng;
	

	FSkillData():
	SkillID(0),
	SkillType(ESkillType::BaseSkill),
	Type5(EFiveElementType::Earth),
	Stemina(0),
	Cooldown(0),
	NumValue(0),
	RateValue(0),
	StatusEffectID(TArray<int32>()),
	LevelForDetected(0),
	QuestID(0),
	SoulNeed(0),
	SkillPoint(0),
	BlockedBy(TArray<int32>()),
	Block(TArray<int32>()),
	SkillThumbNail(nullptr),
	DescriptionKor(FText()),
	DescriptionEng(FText())
	{}
};