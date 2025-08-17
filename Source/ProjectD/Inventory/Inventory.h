// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DPlayerSystemWidget.h"
#include "Blueprint/UserWidget.h"
#include "Inventory.generated.h"

class UInventoryStatusBar;
class ADPlayer;
class UItemDescription;
class URadialQuickSlot;
class UTextBlock;
class UButton;
class UInventoryGrid;
UCLASS()
class PROJECTD_API UInventory : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent) override;

private:
	// different inventory panel by item type
	UPROPERTY(meta = (BindWidget))
	class UWidgetSwitcher* GridSwitcher;

	UPROPERTY(meta = (BindWidget))
	UInventoryGrid* ConsumeGrid;

	UPROPERTY(meta = (BindWidget))
	UInventoryGrid* WeaponGrid;

	UPROPERTY(meta = (BindWidget))
	UInventoryGrid* ClothesGrid;

	UPROPERTY(meta = (BindWidget))
	UItemDescription* ItemDescription;

	UPROPERTY(meta = (BindWidget))
	UInventoryStatusBar* StatusBar;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RowNum = 4;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ColumnNum = 6;

public:
	UPROPERTY(meta = (BindWidget))
	UButton* ConsumeButton;
	
	UPROPERTY(meta = (BindWidget))
	UButton* WeaponButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ClothesButton;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class UItemSlot> ItemSlotClass;

private:
	UFUNCTION()
	void SwitchToComsumeGrid();

	UFUNCTION()
	void SwitchToWeaponGrid();

	UFUNCTION()
	void SwitchToClothesGrid();

public:
	void SetItemDescription(FText Text);

	void SetItemPrice(FText Text);

	void Update();
	
private:
	int32 ViewportX;
	int32 ViewportY;

	UPROPERTY()
	ADPlayer* Player;

	UFUNCTION(BlueprintCallable)
	void ToggleOff();
};
