// Fill out your copyright notice in the Description page of Project Settings.


#include "SkillSlot.h"

#include "DPlayer.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Image.h"
#include "Inventory/DragNDropOperation.h"
#include "Components/DPlayerSystemWidget.h"
#include "Kismet/GameplayStatics.h"

void USkillSlot::NativeConstruct()
{
	Super::NativeConstruct();

	if (SkillID && SkillDataTable)
	{
		FSkillData* FoundData = SkillDataTable->FindRow<FSkillData>(FName(*FString::FromInt(SkillID)), TEXT(""));
		if (FoundData)
			SkillData = *FoundData;
	}

	HoverColor = FLinearColor(0.52f, 0.52f, 0.52f, 0.2f);
}

FReply USkillSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		FEventReply EventReply = UWidgetBlueprintLibrary::DetectDragIfPressed(
			InMouseEvent, this, EKeys::LeftMouseButton);
		return EventReply.NativeReply;
	}
	
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void USkillSlot::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	// set custom UDragDropOperation child class as an OurOperation
	// and save -> send the slot information 
	UDragNDropOperation* DragNDropOperation = NewObject<UDragNDropOperation>();
	DragNDropOperation->SkillSlot = this;
	
	// make image visibility visual while dragging
	DragNDropOperation->DefaultDragVisual = this;
	OutOperation = DragNDropOperation;

	UE_LOG(LogTemp, Warning, TEXT("NativeOnDragDetected: %d"), SkillID);
}

bool USkillSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	UE_LOG(LogTemp, Warning, TEXT("NativeOnDrop SlotType: %d"), SlotType);
	
	if (UDragNDropOperation* DragNDropOperation = Cast<UDragNDropOperation>(InOperation))
	{
		USkillSlot* OtherSkillSlot = DragNDropOperation->SkillSlot;

		// if both slots are skill tree slot, DragNDrop is forbidden
		// skill tree -> quick (O, set) skill tree -> skill tree (X)
		// quick -> skill tree (X) quick -> quick (O, switch) 
		
		// if the previous slot contains a skill
		if (OtherSkillSlot && OtherSkillSlot->SkillDataTable && OtherSkillSlot->img_Icon)
		{
			// quick -> quick, switch data and appearance with this slot
			if (OtherSkillSlot->SlotType == ESkillSlotType::Quick && SlotType == ESkillSlotType::Quick)	
				SwitchSkillDataNAppearance(OtherSkillSlot);
			// skill tree -> quick, set the quick slot
			if (OtherSkillSlot->SlotType == ESkillSlotType::SkillTree && SlotType == ESkillSlotType::Quick)
				SetSkillDataNAppearance(OtherSkillSlot);
			
		}
	}

	if (SlotType == ESkillSlotType::Quick)
	{
		if (QuickSlotID)
		{
			ADPlayer* Player = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
			if (Player)
			{
				Player->GetPlayerSystemWidget()->SkillQuickSlotMap.Add(QuickSlotID, SkillData);
			}
		}
	}
	
	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

void USkillSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	// hover image
	img_Icon->SetColorAndOpacity(HoverColor);
}

void USkillSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	// original image
	if (SkillID)
		img_Icon->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
	else
	{
		img_Icon->SetOpacity(0.0f);
	}
}

void USkillSlot::SetEmptySlot()
{
	// data
	SkillID = 0;
	SkillData = FSkillData();
	SlotType = ESkillSlotType::None;

	// appearance
	img_Icon->SetBrushFromTexture(nullptr);
	SetEmptyTintOpacity();
}

void USkillSlot::SetSkillDataNAppearance(USkillSlot* OtherSkillSlot)
{
	FSkillData NewSkillData = OtherSkillSlot->SkillData;
	
	// data
	SkillID = OtherSkillSlot->SkillID;
	SkillData = NewSkillData;

	// appearance
	img_Icon->SetBrushFromTexture(NewSkillData.SkillThumbNail);
	SetItemTintOpacity();
}

void USkillSlot::SwitchSkillDataNAppearance(USkillSlot* OtherSkillSlot)
{
	int32 OtherSkillID = OtherSkillSlot->SkillID;
	UDataTable* OtherSkillDataTable = OtherSkillSlot->SkillDataTable;
	FSkillData OtherSkillData = OtherSkillSlot->SkillData;
	
	// If this slot already had a skill, send the skill to the other slot
	if (SkillID)
		OtherSkillSlot->SetSkillDataNAppearance(this);
	else
		OtherSkillSlot->SetEmptySlot();
	
	// set this slot
	SkillID = OtherSkillID; 	
	SkillDataTable = OtherSkillDataTable;
	SkillData = OtherSkillData;
}

void USkillSlot::SetItemTintOpacity()
{
	img_Icon->SetBrushTintColor(FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f)));
	img_Icon->SetColorAndOpacity(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
}

void USkillSlot::SetEmptyTintOpacity()
{
	img_Icon->SetOpacity(0.0f);
}
