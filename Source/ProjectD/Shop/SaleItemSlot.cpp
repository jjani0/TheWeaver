// Fill out your copyright notice in the Description page of Project Settings.


#include "Shop/SaleItemSlot.h"
#include "ItemSellPopup.h"
#include "DItemTags.h"
#include "DPlayer.h"
#include "DPlayerState.h"
#include "DPlayerSystemWidget.h"
#include "Shop.h"
#include "ShopItemDescription.h"
#include "ShopNPC.h"
#include "Dialogue/TalkableShopNPC.h"
#include "Kismet/GameplayStatics.h"


FReply USaleItemSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton) && ItemData)
	{
		UItemSellPopup* ItemSellPopup = CreateWidget<UItemSellPopup>(this, ItemSellPopupClass);
		if (ItemSellPopup)
		{
			ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
			if (Player && Player->GetPlayerSystemWidget())
			{
				int32 ItemCount = Player->GetPlayerSystemWidget()->GetItemCount(ItemData->ItemName);
				ItemSellPopup->OnSellConfirmed.BindUObject(this, &USaleItemSlot::SellItems);
				ItemSellPopup->Init(ItemCount);
				ItemSellPopup->AddToViewport(2200);
			}
		}
	}
	
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void USaleItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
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

void USaleItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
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

void USaleItemSlot::SellItems(int32 ItemsforSale)
{
	// earn money
	ADPlayerState* PlayerState = Cast<ADPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0));
	if (PlayerState)
	{
		PlayerState->AddMoney(ItemsforSale * ItemData->Price);
	}
	
	// update items in inventory
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player && Player->GetPlayerSystemWidget())
	{
		/*int32 ItemCount = Player->GetPlayerSystemWidget()->GetItemCount(ItemData->ItemName);
		Player->GetPlayerSystemWidget()->UpdateItemCountMap(ItemData->ItemName, ItemCount - ItemsforSale);*/

		// RowName, ItemName should be different: RowName for key, ItemName just for displaying on widget 
		int32 ItemCount = Player->GetPlayerSystemWidget()->GetItemCount(RowName);
		Player->GetPlayerSystemWidget()->UpdateItemCountMap(RowName, ItemCount - ItemsforSale);

		// update this slot and shop
		UpdateSlot(ItemCount - ItemsforSale);

		if (ItemCount - ItemsforSale == 0)
		{
			Player->GetPlayerSystemWidget()->RemoveFromItemCountMap(ItemData->ItemName);
			SetEmptySlot();
		}
	}
}
