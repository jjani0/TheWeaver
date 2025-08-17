// Fill out your copyright notice in the Description page of Project Settings.


#include "Shop/ShopItemDescription.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"

void UShopItemDescription::NativeConstruct()
{
	Super::NativeConstruct();

	ItemImage->SetOpacity(0.0f);
}

void UShopItemDescription::SetItemImage(UTexture2D* NewTexture)
{
	if (NewTexture == nullptr)
	{
		ItemImage->SetOpacity(0.0f);
	}
	else
	{
		ItemImage->SetOpacity(1.0f);
	}
	ItemImage->SetBrushFromTexture(NewTexture);
}

void UShopItemDescription::SetItemName(FText NewText)
{
	ItemName->SetText(NewText);
}
