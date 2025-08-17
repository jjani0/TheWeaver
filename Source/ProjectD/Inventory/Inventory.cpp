// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/Inventory.h"

#include "DGameInstance.h"
#include "DPlayerSystemWidget.h"
#include "InventoryGrid.h"
#include "ItemDescription.h"
#include "RadialQuickSlot.h"
#include "InventoryStatusBar.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/GameplayStatics.h"
#include "Player/DPlayer.h"
#include "UI/DSkillQuickSlotHUD.h"

void UInventory::NativeConstruct()
{
	Super::NativeConstruct();

	if (!GridSwitcher || !ConsumeGrid || !WeaponGrid || !ClothesGrid) return;

	// get inventory items from player
	Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player && Player->GetPlayerSystemWidget())
	{
		ConsumeButton->OnClicked.AddDynamic(this, &UInventory::SwitchToComsumeGrid);
		WeaponButton->OnClicked.AddDynamic(this, &UInventory::SwitchToWeaponGrid);
		ClothesButton->OnClicked.AddDynamic(this, &UInventory::SwitchToClothesGrid);
	}
	
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		PlayerController->GetViewportSize(ViewportX, ViewportY);
	}
	
	if (StatusBar)
	{
		StatusBar->InitStatusBar();
	}
}

FReply UInventory::NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent)
{
	if (KeyEvent.GetKey() == EKeys::I)
	{
		ToggleOff();

		return FReply::Handled();
	}
	
	return FReply::Unhandled();
}

void UInventory::SwitchToComsumeGrid()
{
	Player->GetPlayerSystemWidget()->RadialQuickSlot->SetVisibility(ESlateVisibility::Visible);
	GridSwitcher->SetActiveWidgetIndex(0);
}

void UInventory::SwitchToWeaponGrid()
{
	Player->GetPlayerSystemWidget()->RadialQuickSlot->SetVisibility(ESlateVisibility::Collapsed);
	GridSwitcher->SetActiveWidgetIndex(1);
}

void UInventory::SwitchToClothesGrid()
{
	Player->GetPlayerSystemWidget()->RadialQuickSlot->SetVisibility(ESlateVisibility::Collapsed);
	GridSwitcher->SetActiveWidgetIndex(2);
}

void UInventory::SetItemDescription(FText Text)
{
	ItemDescription->SetItemDescription(Text);
}

void UInventory::SetItemPrice(FText Text)
{
	ItemDescription->SetItemPrice(Text);
}

void UInventory::Update()
{
	ConsumeGrid->SortItemsByTag();
	WeaponGrid->SortItemsByTag();
	ClothesGrid->SortItemsByTag();
}

void UInventory::ToggleOff()
{
	// hide inventory
	SetVisibility(ESlateVisibility::Collapsed);
	Player->GetPlayerSystemWidget()->RadialQuickSlot->SetVisibility(ESlateVisibility::Collapsed);

	// show mainHUD
	UDUIManager* UIManager = GetWorld()->GetGameInstance<UDGameInstance>()->GetUIManager();
	if (UIManager) UIManager->SetVisibleMainHUD(true);
		
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		FInputModeGameOnly Input;
		PlayerController->SetInputMode(Input);
		
		PlayerController->bShowMouseCursor = false;
	}
}

