// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/ItemDescription.h"

#include "Components/TextBlock.h"

void UItemDescription::SetItemDescription(FText Text)
{
	ItemDescription->SetText(Text);
}

void UItemDescription::SetItemPrice(FText Text)
{
	Value->SetText(Text);
}
