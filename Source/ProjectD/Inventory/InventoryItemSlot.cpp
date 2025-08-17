// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryItemSlot.h"

#include "DAbilitySystemComponent.h"
#include "DItemTags.h"
#include "DPlayer.h"
#include "Inventory.h"
#include "DPlayerSystemWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void UInventoryItemSlot::NativeConstruct()
{
	Super::NativeConstruct();
	
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player)
	{
		PlayerInventory = Player->GetPlayerSystemWidget()->Inventory;
	}
}

FReply UInventoryItemSlot::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry,
	const FPointerEvent& InMouseEvent)
{
	// LMB double click
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton) && ItemData)
	{
		if (ItemData->ItemTag.MatchesTag(DTAG_ITEM_CONSUMABLE_FOOD)) ConsumeItem();
	}
	
	return Super::NativeOnMouseButtonDoubleClick(InGeometry, InMouseEvent);
}

void UInventoryItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	IMG_Hover->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 0.8f));
	
	if (ItemData && PlayerInventory && PlayerInventory->IsVisible())
	{
		PlayerInventory->SetItemDescription(ItemData->Description);
		if (ItemData->Price != 0)
		{
			PlayerInventory->SetItemPrice(FText::AsNumber(ItemData->Price));
		}
	}
}

void UInventoryItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	
	if (ItemData && PlayerInventory && PlayerInventory->IsVisible())
	{
		PlayerInventory->SetItemDescription(FText());
		PlayerInventory->SetItemPrice(FText());
	}
}
