// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/ItemDescription.h"
#include "ShopItemDescription.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class PROJECTD_API UShopItemDescription : public UItemDescription
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemNumInInventory;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemName;
	
public:
	void SetItemImage(UTexture2D* NewTexture);

	void SetItemName(FText NewText);
};
