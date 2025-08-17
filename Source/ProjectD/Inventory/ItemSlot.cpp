// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/ItemSlot.h"

#include "DItemTags.h"
#include "DPlayer.h"
#include "DragNDropOperation.h"
#include "Inventory.h"
#include "RadialQuickSlot.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "AbilitySystemComponent.h"
#include "DAbilitySystemComponent.h"
#include "DCharacterAttr.h"
#include "DGAHeal.h"
#include "DragWidget.h"
#include "Slate/SGameLayerManager.h"

void UItemSlot::NativeConstruct()
{
	Super::NativeConstruct();

	// set mouse input enabled
	SetIsEnabled(true);

	IMG_SelectedBorder->SetVisibility(ESlateVisibility::Hidden);
	
	// BroadCast
	// ItemButton->OnHovered.AddDynamic(this, &UInventory::SetItemDescription);
}

FReply UItemSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// LMB on slot
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		FEventReply EventReply = UWidgetBlueprintLibrary::DetectDragIfPressed(
			InMouseEvent, this, EKeys::LeftMouseButton);
		return EventReply.NativeReply;
	}

	// RMB on slot
	// popup widget from inventory
	if (InMouseEvent.IsMouseButtonDown(EKeys::RightMouseButton))
	{
		
	}
	
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

// hover
void UItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	
	IMG_Hover->SetColorAndOpacity(FLinearColor(0.6f, 0.6f, 0.6f, 0.2f));
	
	/*if (SlotType != ESlotType::Quick)
	{
		IMG_Item->SetColorAndOpacity(FLinearColor(0.52f, 0.52f, 0.52f, 0.2f));
	}*/

	bIsMouseEntered = true;
}

void UItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	IMG_Hover->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.1f));
	/*if (SlotType != ESlotType::Quick)
	{
		if (ItemData)
		{
			IMG_Item->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
		}
		else
		{
			IMG_Item->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.0f));
		}
	}*/
	
	bIsMouseEntered = false;
}

void UItemSlot::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
                                     UDragDropOperation*& OutOperation)
{
	// Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	// set as an OutOperation (UDragDropOperation)
	UDragNDropOperation* DragNDropOperation = NewObject<UDragNDropOperation>();
	DragNDropOperation->ItemSlot = this;
	DragNDropOperation->Text = Num->GetText();
	if (ItemData) DragNDropOperation->Texture2D = ItemData->ItemThumbNail;

	// make image visual while dragging
	UDragWidget* DragWidget = CreateWidget<UDragWidget>(GetWorld(), DragWidgetClass);
	if (DragWidget)
	{
		UTexture2D* Texture = Cast<UTexture2D>(IMG_Item->GetBrush().GetResourceObject());
		if (Texture)
		{
			DragWidget->SetImage(Texture);
			DragNDropOperation->DefaultDragVisual = DragWidget;
		}
	}

	// set as an OutOperation
	OutOperation = DragNDropOperation;

	UE_LOG(LogTemp, Warning, TEXT("NativeOnDragDetected"));
}

bool UItemSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	UDragNDropOperation* DragNDropOperation = Cast<UDragNDropOperation>(InOperation);
	UItemSlot* PrevItemSlot = DragNDropOperation->ItemSlot;

	if (DragNDropOperation)
	{
		// switch image
		if (PrevItemSlot != this && PrevItemSlot->ItemData && PrevItemSlot->IMG_Item)
		{
			// set image on this slot
			SetSlot(PrevItemSlot->RowName, PrevItemSlot->Count, PrevItemSlot->ItemData);

			// set the previous slot empty
			PrevItemSlot->SetEmptySlot();
		}
	}
	
	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

	/*ADPlayer* player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (player && SlotNumber)
	{
		player->InventoryComponent->RadialQuickSlotItemDataMap[SlotNumber] = *ItemData;
		player->InventoryComponent->RadialQuickSlot->UpdateItems();
	}*/
	//
	// // set items on item quick slot UI
	// if (PrevItemSlot != this && PrevItemSlot->SlotType != ESlotType::Quick && SlotType == ESlotType::Quick)
	// {
	// 	ADPlayer* player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	// 	if (player && SlotNumber)
	// 	{
	// 		// to send information of items from inventory quick slot to quick slot UI 
	// 		player->InventoryComponent->RadialQuickSlotItemDataMap.Add(SlotNumber, *ItemData);
	// 		player->InventoryComponent->RadialQuickSlot->UpdateItems();
	// 	}
	// }


void UItemSlot::SetSlot(FName NewRowName, int32 NewCount, FItemData* NewItemData)
{
	// set UTexture2D on UImage
	FSlateBrush Brush;
	Brush.SetResourceObject(NewItemData->ItemThumbNail);
	IMG_Item->SetBrush(Brush);
	SetItemSlotTintOpacity();
	
	RowName = NewRowName;
	Count = NewCount;
	ItemData = NewItemData;
	if (!NewItemData->ItemTag.MatchesTag(DTAG_ITEM_EQUIPMENT))
	{
		Num->SetText(FText::AsNumber(NewCount));
	}
}

void UItemSlot::ConsumeItem()
{
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player)
	{
		// reduce number of items by 1
		Count--;
		TMap<FName, int32>& ItemCountMap = Player->GetPlayerSystemWidget()->PlayerItemCountMap;
		ItemCountMap[RowName]--;
		UE_LOG(LogTemp, Warning, TEXT("UItemSlot::ConsumeItem(), ItemCountMap[RowName]: %i"), ItemCountMap[RowName]);
		
		// set number of object text
		Num->SetText(FText::AsNumber(ItemCountMap[RowName]));

		// TODO: Different Heal -> Change Data Table
		UDAbilitySystemComponent* ASC = Cast<UDAbilitySystemComponent>(Player->GetAbilitySystemComponent());
		if (ASC)
		{
			ASC->Heal(ItemData->HealLevel);
		}

		// delete item if it is done
		if (ItemCountMap[RowName] <= 0)
		{
			SetEmptySlot();
		}
	}
}

void UItemSlot::SetItemSlotTintOpacity()
{
	IMG_Item->SetBrushTintColor(FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f)));
	IMG_Item->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
}

void UItemSlot::SetEmptySlotTintOpacity()
{
	IMG_Item->SetBrushTintColor(FSlateColor(FLinearColor(0.0f, 0.0f, 0.0f)));
	IMG_Item->SetColorAndOpacity(FLinearColor(0.0f, 0.0f, 0.0f, 0.0f));
}

void UItemSlot::SetEmptySlot()
{
	IMG_Item->SetBrushFromTexture(nullptr);
	SetEmptySlotTintOpacity();
	Num->SetText(FText());
	ItemData = nullptr;
}

void UItemSlot::UpdateSlot(int32 NewCount)
{
	Num->SetText(FText::AsNumber(NewCount));
}

