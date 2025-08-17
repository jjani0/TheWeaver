// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/ItemSlot.h"
#include "ShopItemSlot.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UShopItemSlot : public UItemSlot
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;
	
	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

	virtual void SetSlot(FName NewRowName, int32 NewCount, FItemData* NewItemData) override;
	
	void BuyItem();

	void UpdateShop(AActor* Actor);

	UPROPERTY(meta=(BindWidget))
	UImage* IMG_Coins;
	
	UPROPERTY(meta=(BindWidget))
	UTextBlock* PriceBlock;
	
};
