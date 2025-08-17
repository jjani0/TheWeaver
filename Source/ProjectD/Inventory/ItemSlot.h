// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "ItemData.h"
#include "Blueprint/UserWidget.h"
#include "ItemSlot.generated.h"


class UInventory;

UENUM()
enum class ESlotType
{
	Inventory,
	Quick,
	Shop,
	None
};


class UImage;
class UDragImage;
class UButton;
class UTextBlock;
UCLASS(Blueprintable)
class PROJECTD_API UItemSlot : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	
	// Drag and Drop
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;

	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	bool bIsMouseEntered = false;
	
public:
	// meta 
	UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
	UImage* IMG_Item;

	UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
	UImage* IMG_SelectedBorder;
	
	UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
	UTextBlock* Num;

	UPROPERTY(meta = (BindWidget), EditAnywhere, BlueprintReadWrite)
	UImage* IMG_Hover;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UUserWidget> DragWidgetClass;
	
public:
	FName RowName;
	int32 Count;
	
	FItemData* ItemData;
	
public:
	FItemData* GetItemData() const { return ItemData; }

// type
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESlotType SlotType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SlotNumber;
	
public:
	virtual void SetSlot(FName NewRowName, int32 NewCount, FItemData* NewItemData);

	void SetEmptySlot();

	void UpdateSlot(int32 NewCount);
	
// item functions
protected:
	UFUNCTION()
	void ConsumeItem();

public:
	UFUNCTION()
	void SetItemSlotTintOpacity();
	
	UFUNCTION()
	void SetEmptySlotTintOpacity();
};
