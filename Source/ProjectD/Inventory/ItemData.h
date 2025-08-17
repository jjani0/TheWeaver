// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ItemData.generated.h"



UENUM(BlueprintType)
enum class EItemStatus : uint8
{
	InShop,
	InInventory,
	OnLevel,
	NPC,
	None
};


USTRUCT(BlueprintType)
struct FItemData: public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemStatus ItemStatus;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag ItemTag;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Price;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool IsStackable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NumofItems;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealLevel;

	// UTexture2D*, UStaticMesh*는 CSV에서 리소스 경로 (Soft Object Path) 로 사용
	//UTexture2D*, UStaticMesh* 같은 에셋 포인터를 DataTable (CSV) 에서 Soft Object Path 문자열로
	//불러올 경우, 언리얼 에디터에서 자동으로 처리
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* ItemThumbNail;
	
	// item mesh
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* ItemMesh;

	FItemData()
		:
	ItemName(FName()),
	ItemStatus(EItemStatus::None),
	ItemTag(FGameplayTag::EmptyTag),
	Description(FText::GetEmpty()),
	Price(0),
	IsStackable(false),
	NumofItems(0),
	HealLevel(0.0),
	ItemThumbNail(nullptr),
	ItemMesh(nullptr)
	{}
};