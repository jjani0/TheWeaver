// Fill out your copyright notice in the Description page of Project Settings.


#include "Shop/ItemSellPopup.h"

#include "DPlayer.h"
#include "DPlayerState.h"
#include "DPlayerSystemWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UItemSellPopup::NativeConstruct()
{
	Super::NativeConstruct();

	BackGround->OnClicked.AddDynamic(this, &UItemSellPopup::RemoveWidget);
	ConfirmButton->OnClicked.AddDynamic(this, &UItemSellPopup::ConfirmButtonClicked);
}

FReply UItemSellPopup::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	float WheelDelta = InMouseEvent.GetWheelDelta();

	if (WheelDelta > 0.f)
	{
		// if item number is below max items
		if (NumItemsForSale < MaxNumItems)
		{
			NumItemsForSale++;
			NumberBlock->SetText(FText::AsNumber(NumItemsForSale));
		}
	}
	else if (WheelDelta < 0.f)
	{
		// if item number is 1
		if (NumItemsForSale > 1)
		{
			NumItemsForSale--;
			NumberBlock->SetText(FText::AsNumber(NumItemsForSale));
		}
	}
	
	return Super::NativeOnMouseWheel(InGeometry, InMouseEvent);
}

void UItemSellPopup::Init(int32 Num)
{
	NumItemsForSale = 1;
	MaxNumItems = Num;
}

void UItemSellPopup::ConfirmButtonClicked()
{
	// send number of items for sale to item slot by delegate
	OnSellConfirmed.Execute(NumItemsForSale);
	RemoveWidget();
}

void UItemSellPopup::RemoveWidget()
{
	RemoveFromParent();
}
