// Fill out your copyright notice in the Description page of Project Settings.


#include "Shop.h"

#include "DPlayer.h"
#include "DPlayerState.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Inventory/ItemData.h"
#include "Inventory/ItemSlot.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/WidgetSwitcher.h"
#include "Dialogue/Dialogue.h"
#include "Dialogue/TalkableShopNPC.h"
#include "Inventory/InventoryGrid.h"
#include "Kismet/GameplayStatics.h"

void UShop::NativeConstruct()
{

	Super::NativeConstruct();

	PurchaseTab->OnClicked.AddDynamic(this, &UShop::SwitchPurchaseTab);
	SaleTab->OnClicked.AddDynamic(this, &UShop::SwitchSaleTab);
	ExitButton->OnClicked.AddDynamic(this, &UShop::ExitShop);

	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UShop::Init, 0.2f, false);
}

void UShop::Init()
{
	ADPlayerState* PlayerState = Cast<ADPlayerState>(UGameplayStatics::GetPlayerState(GetWorld(), 0));
	if (PlayerState)
	{
		PlayerState->GetOnMoneyChangedDelegate().AddUObject(this, &UShop::UpdateMoneyBlock);
		MoneyBlock->SetText(FText::AsNumber(PlayerState->GetMoney()));
	}
}

FReply UShop::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::F)
	{
		SetVisibility(ESlateVisibility::Collapsed);

		// return to diaglogue UI
		ATalkableShopNPC* TalkableShopNPC = Cast<ATalkableShopNPC>(OwnerActor);
		if (TalkableShopNPC)
		{
			TalkableShopNPC->Dialogue->SetVisibility(ESlateVisibility::Visible);
			TalkableShopNPC->SetNextDialogue(TalkableShopNPC->NodeIDShop);
		}
		else
		{
			APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
			if (PlayerController)
			{
				FInputModeGameOnly Input;
				PlayerController->SetInputMode(Input);
		
				PlayerController->bShowMouseCursor = false;
			}
		}

		return FReply::Handled();
	}
	
	return FReply::Unhandled();
}

void UShop::SwitchPurchaseTab()
{
	WidgetSwitcher->SetActiveWidget(PurchaseGrid);
}

void UShop::SwitchSaleTab()
{
	SaleGrid->SortItemsByTag();
	WidgetSwitcher->SetActiveWidget(SaleGrid);
}

void UShop::ExitShop()
{
	SetVisibility(ESlateVisibility::Collapsed);

	// return to diaglogue UI
	ATalkableShopNPC* TalkableShopNPC = Cast<ATalkableShopNPC>(OwnerActor);
	if (TalkableShopNPC)
	{
		TalkableShopNPC->Dialogue->SetVisibility(ESlateVisibility::Visible);
		TalkableShopNPC->SetNextDialogue(TalkableShopNPC->NodeIDShop);
	}
}

void UShop::SetOwnerActor(AActor* Actor)
{
	OwnerActor = Actor;
}

void UShop::UpdateMoneyBlock(int32 NewMoney)
{
	MoneyBlock->SetText(FText::AsNumber(NewMoney));
}
