// Fill out your copyright notice in the Description page of Project Settings.


#include "Dialogue/TalkableShopNPC.h"

#include "Dialogue.h"
#include "DialogueData.h"
#include "Components/Button.h"
#include "Inventory/ItemData.h"
#include "Shop/Shop.h"

ATalkableShopNPC::ATalkableShopNPC()
{
}

void ATalkableShopNPC::BeginPlay()
{
	Super::BeginPlay();
	
	bHasOfferedGoods = false;
	bHasExplainedFateCouncil = false;
	bHasItemsForSale = true;
	
	if (ShopClass)
	{
		Shop = CreateWidget<UShop>(GetWorld(), ShopClass);
		Shop->AddToViewport(1200);
		Shop->SetVisibility(ESlateVisibility::Collapsed);
		Shop->SetOwnerActor(this);

		InitShopItemCountMap();
	}
	
	if (Dialogue)
	{
		Dialogue->SetSkipButtonHidden();
	}
}

void ATalkableShopNPC::InitShopItemCountMap()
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

void ATalkableShopNPC::SetNextDialogue(int32 ID)
{
	const FDialogueData* Data = DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(ID)), TEXT(""));
	if (Data)
	{
		NextNodes = Data->NextNodeID;
		// whether next node is a choice or not
		if (NextNodes.Num() == 1)
		{
			int32 NextNode = NextNodes[0];
			if (NextNode != -1)		// get next node data and update dialogue
			{
				SetDialogue(NextNode);
			}
			else	// if it is the last node
			{
				RemoveWidgetAndReturnToGame();
			}
		}
		else
		{
			MultipleChoiceDialogue(ID);
		}
	}

}

void ATalkableShopNPC::MultipleChoiceDialogue(int32 ID)
{
	Super::MultipleChoiceDialogue(ID);

	// refactor manually connecting the nodes
	if (ID == NodeIDExplainFateCouncil)
	{
		// if it is the first time or not
		if (bHasExplainedFateCouncil == false) SetDialogue(NodeIDFirstExplain);
		else SetDialogue(NodeIDAlreadyExplained);
	}
	else if (ID == NodeIDOfferGoods)
	{
		if (bHasOfferedGoods == false) SetDialogue(NodeIDFirstOffer);
		else SetDialogue(NodeIDAlreadyOffered);
	}
	else if (ID == NodeIDAskShop)
	{
		// if the items are left or not
		if (ShopItemCountMap.Num()) SetDialogue(NodeIDShop);
		else SetDialogue(NodeIDNoItemLeft);
	}
	else
	{
		// set choice widget
		SetChoicesBlock(NextNodes);
	}
}

void ATalkableShopNPC::SetDialogue(int32 ID)
{
	if (ID == NodeIDShop)
	{
		Dialogue->SetVisibility(ESlateVisibility::Collapsed);
		AddShopToViewport();
	}
	else
	{
		Super::SetDialogue(ID);
	}
}

void ATalkableShopNPC::SetShopWidgetInVisible(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                              UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Shop) Shop->SetVisibility(ESlateVisibility::Collapsed);
}

void ATalkableShopNPC::AddShopToViewport()
{
	// hide other UIs
	Dialogue->SetVisibility(ESlateVisibility::Collapsed);
	
	if (Shop)
	{
		Shop->SetVisibility(ESlateVisibility::Visible);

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

void ATalkableShopNPC::CheckPoints(int32 ID)
{
	Super::CheckPoints(ID);

	if (ID == NodeIDOfferGoods) bHasOfferedGoods = true;
	if (ID == NodeIDExplainFateCouncil) bHasExplainedFateCouncil = true;
}
