// Fill out your copyright notice in the Description page of Project Settings.


#include "SkillTree/ElementSkillTree.h"

#include "DPlayer.h"
#include "SkillData.h"
#include "SkillSlot.h"
#include "Blueprint/WidgetTree.h"
#include "Components/DPlayerSystemWidget.h"
#include "Kismet/GameplayStatics.h"

void UElementSkillTree::NativeConstruct()
{
	Super::NativeConstruct();

	TArray<UWidget*> AllWidgets;
	
}

FReply UElementSkillTree::NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent)
{
	if (KeyEvent.GetKey() == EKeys::K)
	{
		SetVisibility(ESlateVisibility::Collapsed);

		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			FInputModeGameOnly Input;
			PlayerController->SetInputMode(Input);
		
			PlayerController->bShowMouseCursor = false;
		}

		return FReply::Handled();
	}

	TArray<UWidget*> AllWidgets;
	if (WidgetTree)
		WidgetTree->GetAllWidgets(AllWidgets);

	for (UWidget* Widget : AllWidgets)
	{
		USkillSlot* SkillSlot = Cast<USkillSlot>(Widget);
		if (SkillSlot)
		{
			if (SkillSlot->SlotType == ESkillSlotType::SkillTree)
			{
				UE_LOG(LogTemp, Warning, TEXT("SkillSlot->SlotType == ESkillSlotType::SkillTree"));
			}
		}
	}
	
	return FReply::Unhandled();
}

void UElementSkillTree::GetSkillSlotWidgets()
{
	
	
}
