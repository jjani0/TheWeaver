// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "ItemData.h"
#include "ItemSlot.h"
#include "Blueprint/UserWidget.h"
#include "InventoryGrid.generated.h"


class UUniformGridPanel;

UCLASS()
class PROJECTD_API UInventoryGrid : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel* UniformGridPanel;

	UPROPERTY(EditAnywhere, Blueprintable)
	const UDataTable* ItemDataTable;
	
public:
	// row and column settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RowNum = 4;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ColumnNum = 6;

	// for each grid
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESlotType GridType;

	// for each slot
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESlotType SlotType;

	// filtering items (item, clothes)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag GridTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UItemSlot> ItemSlotClass;

public:
	// mutable
	TMap<FName, int32> PlayerItemCountMap;
	
	int ItemNum;
	
	void InitEmptyGrid();
	void InitInventoryGrid();
	void InitShopGrid();

	// update
	UFUNCTION(BlueprintCallable)
	void SortItemsByTag();

	void SetChildSlotAt(int i, FName Name, int32 Count, FItemData* ItemData);
};
