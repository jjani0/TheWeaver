// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/ItemQuickSlot.h"

#include "DItemTags.h"
#include "Components/Image.h"


void UItemQuickSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	//IMG_Item->SetColorAndOpacity(FLinearColor(0.52f, 0.52f, 0.52f, 0.2f));
	IMG_BackGround->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.7f));
}

void UItemQuickSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	if (ItemData) IMG_BackGround->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 1.0f));
	else IMG_BackGround->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 1.0f));
}

void UItemQuickSlot::CheckMouseEnterInQuickSlot()
{
	if (bIsMouseEntered == true && ItemData)
	{
		if (ItemData->ItemTag.MatchesTag(DTAG_ITEM_CONSUMABLE_FOOD))
		{
			ConsumeItem();
		}
	}
}
