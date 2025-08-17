// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/RadialQuickSlot.h"
#include "ItemData.h"
#include "DPlayer.h"
#include "DPlayerSystemWidget.h"
#include "ItemQuickSlot.h"
#include "ItemSlot.h"
#include "Kismet/GameplayStatics.h"

void URadialQuickSlot::NativeConstruct()
{
	Super::NativeConstruct();

	QuickSlots = {QuickSlot1, QuickSlot2, QuickSlot3, QuickSlot4, QuickSlot5};
}
