// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryGrid.h"

#include "DPlayerSystemWidget.h"
#include "ItemSlot.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Kismet/GameplayStatics.h"
#include "Player/DPlayer.h"

void UInventoryGrid::NativeConstruct()
{
	Super::NativeConstruct();

	InitEmptyGrid();
	
	if (GridType == ESlotType::Inventory) InitInventoryGrid();
	else if (GridType == ESlotType::Shop) InitShopGrid();
}

void UInventoryGrid::InitEmptyGrid()
{
	// create empty slots
	for (int32 i = 0; i < RowNum*ColumnNum; i++)
	{
		int ColumnIndex = i % ColumnNum;
		int RowIndex = i / ColumnNum;
		
		UItemSlot* EmptyItemSlot = CreateWidget<UItemSlot>(GetWorld(), ItemSlotClass);
		// slot settings 
		if (EmptyItemSlot)
		{
			EmptyItemSlot->SlotType = SlotType;
			
			UUniformGridSlot* GridSlot = UniformGridPanel->AddChildToUniformGrid(EmptyItemSlot, RowIndex, ColumnIndex);
			if (GridSlot)
			{
				GridSlot->SetHorizontalAlignment(HAlign_Fill);
				GridSlot->SetVerticalAlignment(VAlign_Fill);
			}
		}
	}
}

// DataTable: immutable (for init)
// Init from InventoryItemCountMap (mutable)
void UInventoryGrid::InitInventoryGrid()
{
	// get inventory data map from player
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player && Player->GetPlayerSystemWidget())
	{
		PlayerItemCountMap = Player->GetPlayerSystemWidget()->PlayerItemCountMap;
	}
	
	// sort InventoryItemCountMap items that player got
	int i = 0;
	for (TPair<FName, int32>& Item: PlayerItemCountMap)
	{
		const FName RowName = Item.Key;
		FItemData* ItemData = ItemDataTable->FindRow<FItemData>(RowName, TEXT(""));
		
		// grid type: consumable, weapon, clothes
		if (ItemData->ItemTag.MatchesTag(GridTag))
		{
			// get the child slot
			SetChildSlotAt(i, RowName, Item.Value, ItemData);
			i++;
		}
	}
}

// DataTable: immutable (for init)
// Init from data table
void UInventoryGrid::InitShopGrid()
{
	int j = 0;
	if (ItemDataTable)
	{
		// get every item
		TArray<FName> RowNames = ItemDataTable->GetRowNames();
		for (int32 i = 0; i < RowNames.Num(); i++)
		{
			const FName RowName = RowNames[i];	// key
			FItemData* ItemData = ItemDataTable->FindRow<FItemData>(RowName, TEXT(""));	// value

			if (ItemData->ItemStatus == EItemStatus::InShop)	// only for shop items
			{
				SetChildSlotAt(j, RowName, ItemData->NumofItems, ItemData);
				j++;
			}
		}
	}
}

void UInventoryGrid::SortItemsByTag()
{
	// get inventory data map from player
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player && Player->GetPlayerSystemWidget())
	{
		PlayerItemCountMap = Player->GetPlayerSystemWidget()->PlayerItemCountMap;
	}
	
	int i = 0;
	for (TPair<FName, int32>& Item: PlayerItemCountMap)
	{
		const FName RowName = Item.Key;
		FItemData* ItemData = ItemDataTable->FindRow<FItemData>(RowName, TEXT(""));
		
		// filter items if item is included in this grid type
		if (ItemData->ItemTag.MatchesTag(GridTag))
		{
			SetChildSlotAt(i, RowName, Item.Value, ItemData);
			i++;
		}
	}
}

void UInventoryGrid::SetChildSlotAt(int i, FName Name, int32 Count, FItemData* ItemData)
{
	// i th child slot from the grid
	UItemSlot* ChildSlot = Cast<UItemSlot>(UniformGridPanel->GetChildAt(i));
	if (ChildSlot)
	{
		// set the item information
		if (ItemData)
		{
				ChildSlot->SetSlot(Name, Count, ItemData);
				ChildSlot->SetItemSlotTintOpacity();
		}
	}
}

