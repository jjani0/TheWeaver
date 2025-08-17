// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/Item.h"

#include "Inventory.h"
#include "DPlayerSystemWidget.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Player/DPlayer.h"

AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AItem::BeginPlay()
{
	Super::BeginPlay();

	if (DataTable)
	{
		FItemData* FindData = DataTable->FindRow<FItemData>(RowName, TEXT(""));
		if (FindData)
			ItemData = *FindData;
	}
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AItem::Interact()
{
	Super::Interact();

	ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (Player)
	{
		int32 ItemCount = Player->GetPlayerSystemWidget()->GetItemCount(RowName);
		UE_LOG(LogTemp, Warning, TEXT("ItemCount: %d"), ItemCount);
		Player->GetPlayerSystemWidget()->UpdateItemCountMap(RowName, ++ItemCount);
		Player->GetPlayerSystemWidget()->Inventory->Update();
	}
	
	Destroy();
}