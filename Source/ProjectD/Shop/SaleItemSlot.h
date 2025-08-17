// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/ItemSlot.h"
#include "SaleItemSlot.generated.h"



class UItemSellPopup;
/**
 * 
 */
UCLASS()
class PROJECTD_API USaleItemSlot : public UItemSlot
{
	GENERATED_BODY()

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<UItemSellPopup> ItemSellPopupClass;

	UFUNCTION()
	void SellItems(int32 ItemsforSale);
};
