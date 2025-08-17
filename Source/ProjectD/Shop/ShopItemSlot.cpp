// Fill out your copyright notice in the Description page of Project Settings.


#include "Shop/ShopItemSlot.h"

#include "DPlayer.h"
#include "DPlayerState.h"
#include "Shop.h"
#include "ShopItemDescription.h"
#include "ShopNPC.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/TextBlock.h"
#include "Dialogue/TalkableShopNPC.h"
#include "Inventory/Inventory.h"
#include "Components/DPlayerSystemWidget.h"
#include "Components/Image.h"
#include "GameFramework/PlayerState.h"
#include "Inventory/ItemDescription.h"
#include "Kismet/GameplayStatics.h"
#include "Slate/SGameLayerManager.h"


void UShopItemSlot::NativeConstruct()
{
	Super::NativeConstruct();

	IMG_Coins->SetVisibility(ESlateVisibility::Collapsed);
}

FReply UShopItemSlot::NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// LMB double click
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton) && ItemData)
	{
		BuyItem();
	}
	
	return Super::NativeOnMouseButtonDoubleClick(InGeometry, InMouseEvent);
}

void UShopItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	if (ItemData)
	{
		// get ShopNPC by searching overlapping actors
		ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
		if (Player)
		{
			TArray<AActor*> OverlappingActors;
			Player->GetOverlappingActors(OverlappingActors);
			for (auto Actor : OverlappingActors)
			{
				ATalkableShopNPC* TalkableShopNPC = Cast<ATalkableShopNPC>(Actor);
				if (TalkableShopNPC)
				{
					UShopItemDescription* ShopItemDescription =  Cast<UShopItemDescription>(TalkableShopNPC->Shop->ItemDescription);
					if (ShopItemDescription)
					{
						ShopItemDescription->SetItemName(FText::FromName(ItemData->ItemName));
						ShopItemDescription->SetItemDescription(ItemData->Description);
						ShopItemDescription->SetItemPrice(FText::AsNumber(ItemData->Price));
						ShopItemDescription->SetItemImage(ItemData->ItemThumbNail);
					}
				}
			}
		}
	}
}

void UShopItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	// get ShopNPC by searching overlapping actors
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player)
	{
		TArray<AActor*> OverlappingActors;
		Player->GetOverlappingActors(OverlappingActors);
		for (auto Actor : OverlappingActors)
		{
			ATalkableShopNPC* TalkableShopNPC = Cast<ATalkableShopNPC>(Actor);
			if (TalkableShopNPC)
			{
				UShopItemDescription* ShopItemDescription =  Cast<UShopItemDescription>(TalkableShopNPC->Shop->ItemDescription);
				if (ShopItemDescription)
				{
					ShopItemDescription->SetItemName(FText());
					ShopItemDescription->SetItemDescription(FText());
					ShopItemDescription->SetItemPrice(FText());
					ShopItemDescription->SetItemImage(nullptr);
				}
			}
		}
	}
}

void UShopItemSlot::SetSlot(FName NewRowName, int32 NewCount, FItemData* NewItemData)
{
	Super::SetSlot(NewRowName, NewCount, NewItemData);

	IMG_Coins->SetVisibility(ESlateVisibility::Visible);
	PriceBlock->SetText(FText::AsNumber(NewItemData->Price));
}

void UShopItemSlot::BuyItem()
{
	if (ItemData && ItemData->ItemStatus == EItemStatus::InShop)
	{
		// check whether the player has enough money for items
		ADPlayerState* DPlayerState = Cast<ADPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0));
		if (DPlayerState)
		{
			int32 ItemPrice = ItemData->Price;
			if (DPlayerState->UseMoney(ItemPrice))
			{
				// add on inventory
				ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
				if (Player)
				{
					int32 ItemCount = Player->GetPlayerSystemWidget()->GetItemCount(RowName);
					Player->GetPlayerSystemWidget()->UpdateItemCountMap(RowName, ++ItemCount);
					Player->GetPlayerSystemWidget()->Inventory->Update();

					// delete on shop
					TArray<AActor*> OverlappingActors;
					Player->GetOverlappingActors(OverlappingActors);
					for (auto Actor : OverlappingActors)
					{
						UpdateShop(Actor);
					}
				}
			}
		}
	}
}

void UShopItemSlot::UpdateShop(AActor* Actor)
{
	ATalkableShopNPC* TalkableShopNPC = Cast<ATalkableShopNPC>(Actor);
	if (TalkableShopNPC)
	{
		// inform
		TMap<FName, int32>& ShopItemCountMap = TalkableShopNPC->ShopItemCountMap;
		if (ShopItemCountMap[RowName])
		{
			ShopItemCountMap[RowName]--;

			// UI
			Num->SetText(FText::AsNumber(ShopItemCountMap[RowName]));
			TalkableShopNPC->Shop->ItemDescription->SetItemPrice(FText());

			// gold change

			// delete item if it is done
			if (ShopItemCountMap[RowName] <= 0)
			{
				SetEmptySlot();
				PriceBlock->SetText(FText());
				IMG_Coins->SetVisibility(ESlateVisibility::Collapsed);
			}
		}
	}
}
