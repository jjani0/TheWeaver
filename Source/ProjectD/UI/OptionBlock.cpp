// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/OptionBlock.h"

#include "Components/TextBlock.h"

void UOptionBlock::NativeConstruct()
{
	Super::NativeConstruct();

	TextBlock->SetText(Text);
}
