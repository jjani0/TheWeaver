// Fill out your copyright notice in the Description page of Project Settings.


#include "ShopNPC.h"
#include "Shop.h"
#include "Blueprint/UserWidget.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Inventory/ItemData.h"


AShopNPC::AShopNPC()
{
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("StaticMesh"));
	SkeletalMesh->SetupAttachment(CollisionSphere);
}


void AShopNPC::BeginPlay()
{
	Super::BeginPlay();

	CollisionSphere->OnComponentEndOverlap.AddDynamic(this, &AShopNPC::SetShopWidgetInVisible);
	
	if (ShopClass)
	{
		Shop = CreateWidget<UShop>(GetWorld(), ShopClass);
		Shop->AddToViewport(999);
		Shop->SetVisibility(ESlateVisibility::Collapsed);

		InitShopItemCountMap();
	}
}

void AShopNPC::InitShopItemCountMap()
{
	if (ItemDataTable)
	{
		TArray<FName> RowNames = ItemDataTable->GetRowNames();
		for (int32 i = 0; i < RowNames.Num(); i++)
		{
			const FName RowName = RowNames[i];
			const FItemData* ItemData = ItemDataTable->FindRow<FItemData>(RowName, TEXT(""));
			
			// if the item should be in the player's inventory
			if (ItemData->ItemStatus == EItemStatus::InShop)
			{
				ShopItemCountMap.Add(RowName, ItemData->NumofItems);
			}
		}
	}
}

void AShopNPC::Interact()
{
	Super::Interact();

	if (Shop)
	{
		Shop->SetVisibility(ESlateVisibility::Visible);
		InteractWidget->SetVisibility(false);

		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			// UI mode // 키 입력이 UShop 위젯까지 간다
			FInputModeUIOnly Input;
			Input.SetWidgetToFocus(Shop->TakeWidget());
			Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(Input);

			PlayerController->bShowMouseCursor = true;
			Shop->SetIsFocusable(true);
		}
	}
}

void AShopNPC::SetShopWidgetInVisible(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Shop) Shop->SetVisibility(ESlateVisibility::Collapsed);
}


