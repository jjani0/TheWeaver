// Fill out your copyright notice in the Description page of Project Settings.


#include "Dialogue/ChoiceBlock.h"

#include "DialogueData.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UChoiceBlock::NativeConstruct()
{
	Super::NativeConstruct();

	SetVisibility(ESlateVisibility::Collapsed);
}

void UChoiceBlock::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	HoverImage->SetVisibility(ESlateVisibility::Visible);
}

void UChoiceBlock::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	HoverImage->SetVisibility(ESlateVisibility::Collapsed);
}

FReply UChoiceBlock::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// let others know this block (Node ID) is selected. Broadcast with data
	// Choice Block -> Dialogue -> Actor (SetNextDialogue)
	// Dialogue function needs to be bind to this delegate
	OnChoiceClicked.Broadcast(NodeID);
	
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UChoiceBlock::SetBlock(int32 ID, const FText& Text)
{
	// data information
	NodeID = ID;
	
	// text
	TextBlock->SetText(Text);
	
	// visibility
	SetVisibility(ESlateVisibility::Visible);
	HoverImage->SetVisibility(ESlateVisibility::Collapsed);
}


