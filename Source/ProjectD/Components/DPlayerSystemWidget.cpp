// Fill out your copyright notice in the Description page of Project Settings.


#include "DPlayerSystemWidget.h"

#include "DGameInstance.h"
#include "Inventory/Inventory.h"
#include "Inventory/RadialQuickSlot.h"
#include "Blueprint/UserWidget.h"
#include "UI/DSkillQuickSlotHUD.h"
#include "SkillTree/ElementSkillTree.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "Inventory/Item.h"
#include "Inventory/ItemQuickSlot.h"
#include "UI/OptionUI.h"
#include "Components/CanvasPanelSlot.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UDPlayerSystemWidget::UDPlayerSystemWidget()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
}


// Called when the game starts
void UDPlayerSystemWidget::BeginPlay()
{
	Super::BeginPlay();

	UIManager = GetWorld()->GetGameInstance<UDGameInstance>()->GetUIManager();
	
	// init player item map
	InitItemCountMap();
	
	if (!InventoryClass || !RadialQuickSlotClass)
	{
		DLOG_WARNING(TEXT("InventoryClass or RadialQuickSlotClass is not set"));
		return;
	}
	
	// create widget
	if (InventoryClass)
	{
		Inventory = CreateWidget<UInventory>(GetWorld(), InventoryClass);
		Inventory->AddToViewport(999);
		Inventory->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (RadialQuickSlotClass)
	{
		RadialQuickSlot = CreateWidget<URadialQuickSlot>(GetWorld(), RadialQuickSlotClass);
		RadialQuickSlot->SetRenderScale(FVector2D(.5f, .5f));
		RadialQuickSlot->AddToViewport(1000);
		RadialQuickSlot->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (ElementSkillTreeClass)
	{
		SkillTree = CreateWidget<UElementSkillTree>(GetWorld(), ElementSkillTreeClass);
		SkillTree->AddToViewport();
		SkillTree->SetVisibility(ESlateVisibility::Collapsed);
	}
	
	// Input to game mode
	FInputModeGameOnly Input;
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		PlayerController->SetInputMode(Input);
		PlayerController->bShowMouseCursor = false;
	}
	
	UDGameInstance* GI = GetOwner()->GetGameInstance<UDGameInstance>();
	if (GI)
	{
		if (GI->bHideUI)
		{
			Inventory->SetVisibility(ESlateVisibility::Hidden);
			RadialQuickSlot->SetVisibility(ESlateVisibility::Hidden);
			SkillTree->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}


// Called every frame
void UDPlayerSystemWidget::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}

void UDPlayerSystemWidget::Initialize() const
{
	/*if (PlayerUI)
	{
		PlayerUI->SetAbilitySystemComponent(GetOwner());
	}*/
}

void UDPlayerSystemWidget::SetVisible(bool Visible)
{
	ESlateVisibility Visibility = Visible? ESlateVisibility::Visible : ESlateVisibility::Hidden;
	
	//Inventory->SetVisibility(Visibility);
	//RadialQuickSlot->SetVisibility(Visibility);
	//PlayerUI->SetVisibility(Visibility);
	//SkillTree->SetVisibility(Visibility);
}

void UDPlayerSystemWidget::InitItemCountMap()
{
	if (ItemDataTable)
	{
		TArray<FName> RowNames = ItemDataTable->GetRowNames();
		for (int32 i = 0; i < RowNames.Num(); i++)
		{
			const FName RowName = RowNames[i];
			const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(RowName, TEXT(""));
			
			// if the item should be in the player's inventory
			if (ItemData->ItemStatus == EItemStatus::InInventory)
			{
				PlayerItemCountMap.Add(RowName, ItemData->NumofItems);
			}
		}
	}
}

void UDPlayerSystemWidget::UpdateItemCountMap(FName Name, int32 Count)
{
	if (PlayerItemCountMap.Find(Name))	// if the key exists
	{
		PlayerItemCountMap[Name] = Count;
	}
	else	// if it is a new item
	{
		PlayerItemCountMap.Add(Name, Count);
	}

	//update Inventory UI
	Inventory->Update();
}

void UDPlayerSystemWidget::RemoveFromItemCountMap(FName Name)
{
	if (PlayerItemCountMap.Find(Name))
	{
		PlayerItemCountMap.Remove(Name);

		//update Inventory UI
		Inventory->Update();
	}
}

int32 UDPlayerSystemWidget::GetItemCount(FName Name)
{
	if (PlayerItemCountMap.Find(Name))
	{
		return *PlayerItemCountMap.Find(Name);
	}
	else
	{
		return 0;
	}
}

void UDPlayerSystemWidget::ToggleInventoryToViewport()
{
	if (Inventory && RadialQuickSlot)
	{
		if (!Inventory->IsVisible())
		{
			ToggleOnInventoryToViewport();
		}
	}
}

void UDPlayerSystemWidget::ToggleOnInventoryToViewport()
{
	// hide main HUD
	UIManager->SetVisibleMainHUD(false);
	
	RadialQuickSlot->SetRenderTranslation(FVector2D::ZeroVector);
	RadialQuickSlot->SetRenderTranslation(FVector2D(600.f, 200.f));
	
	Inventory->SetVisibility(ESlateVisibility::Visible);
	RadialQuickSlot->SetVisibility(ESlateVisibility::Visible);

	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		// UI mode
		FInputModeUIOnly Input;
		Input.SetWidgetToFocus(Inventory->TakeWidget());
		Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		Inventory->SetIsFocusable(true);
		PlayerController->SetInputMode(Input);
		PlayerController->bShowMouseCursor = true;
	}

	/*UCanvasPanelSlot* Slot = Cast<UCanvasPanelSlot>(RadialQuickSlot->Slot);
	if (Slot)
	{
		Slot->SetAnchors(FAnchors(1.0f, 0.0f));
		Slot->SetAlignment(FVector2D(1.0f, 0.f));
		Slot->SetPosition(FVector2D(-100.0f, -100.0f));
		UE_LOG(LogTemp, Warning, TEXT("RadialQuickSlot Slot Exists"));
	}*/

	//PlayerUI->SetVisibility(ESlateVisibility::Collapsed);
}


void UDPlayerSystemWidget::ToggleRadialQuickSlotViewport()
{
	if (RadialQuickSlot->IsVisible())
	{
		ExitRadialQuickSlotViewport();
	}
	else
	{
		AddRadialQuickSlotToViewport();
	}
	
}

void UDPlayerSystemWidget::AddRadialQuickSlotToViewport()
{
	if (RadialQuickSlot)
	{
		RadialQuickSlot->SetRenderTranslation(FVector2D::ZeroVector);
		RadialQuickSlot->SetVisibility(ESlateVisibility::Visible);
		//RadialQuickSlot->UpdateItems();
		UE_LOG(LogTemp, Warning, TEXT("UInventoryComponent::AddRadialQuickSlotToViewport"));
		
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			// UI mode
			FInputModeGameAndUI Input;
			PlayerController->SetInputMode(Input);

			PlayerController->bShowMouseCursor = true;
		}
	}
}

void UDPlayerSystemWidget::ExitRadialQuickSlotViewport()
{
	if (RadialQuickSlot && RadialQuickSlot->IsVisible())
	{
		// check whether the pointer of the mouse is inside the widget or not
		for (UItemQuickSlot* ItemQuickSlot: RadialQuickSlot->QuickSlots)
		{
			ItemQuickSlot->CheckMouseEnterInQuickSlot();
		}
		
		//!PlayerController->IsInputKeyDown(EKeys::V)
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			RadialQuickSlot->SetVisibility(ESlateVisibility::Collapsed);
			
			// UI mode
			FInputModeGameOnly Input;
			PlayerController->SetInputMode(Input);

			PlayerController->bShowMouseCursor = false;
		}
	}
}

void UDPlayerSystemWidget::ToggleSkillTreeToViewport()
{
	if (SkillTree)
	{
		if (SkillTree->GetVisibility() != ESlateVisibility::Visible)
		{
			ToggleOnSkillTreeToViewport();
		}
	}
}

void UDPlayerSystemWidget::ToggleOnSkillTreeToViewport()
{
	SkillTree->SetVisibility(ESlateVisibility::Visible);

	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		// UI mode
		FInputModeUIOnly Input;
		Input.SetWidgetToFocus(SkillTree->TakeWidget());
		Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PlayerController->SetInputMode(Input);

		PlayerController->bShowMouseCursor = true;
	}
}

void UDPlayerSystemWidget::InteractWithActor()
{
	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player)
	{
		TArray<AActor*> OverlappingActors;
		Player->GetOverlappingActors(OverlappingActors);
		for (AActor* OverlappingActor: OverlappingActors)
		{
			AInteractableActor* InteractableActor = Cast<AInteractableActor>(OverlappingActor);
			if (InteractableActor)
			{
				InteractableActor->Interact();
			}
		}
	}
}



