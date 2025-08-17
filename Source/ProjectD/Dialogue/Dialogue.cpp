// Fill out your copyright notice in the Description page of Project Settings.


#include "Dialogue/Dialogue.h"

#include "ChoiceBlock.h"
#include "IntroActor.h"
#include "TalkableNPC.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

void UDialogue::NativeConstruct()
{
	Super::NativeConstruct();

	ChoiceBlock1->OnChoiceClicked.AddDynamic(this, &UDialogue::HandleChoiceClicked);
	ChoiceBlock2->OnChoiceClicked.AddDynamic(this, &UDialogue::HandleChoiceClicked);
	ChoiceBlock3->OnChoiceClicked.AddDynamic(this, &UDialogue::HandleChoiceClicked);
	ChoiceBlock4->OnChoiceClicked.AddDynamic(this, &UDialogue::HandleChoiceClicked);

	SkipButton->OnClicked.AddDynamic(this, &UDialogue::Skip);
}

void UDialogue::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	ATalkableNPC* TalkableNPC = Cast<ATalkableNPC>(OwningActor);
	if (TalkableNPC && TalkableNPC->bIsNextNodeAvailable)
	{
		SkipButton->SetVisibility(ESlateVisibility::Collapsed);
	}
}

FReply UDialogue::NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent)
{
	//if there is an owner of this dialogue and if the cooldown is over
 	AIntroActor* IntroActor = Cast<AIntroActor>(OwningActor);
	if (IntroActor && IntroActor->bIsNextNodeAvailable)
	{
		if (KeyEvent.GetKey() == EKeys::SpaceBar)
		{
			//  set the next dialogue
			IntroActor->SetNextDialogue(NodeID);

			return FReply::Handled();
		}
	}
	return Super::NativeOnKeyDown(Geometry, KeyEvent);
}

FReply UDialogue::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	//if there is an owner of this dialogue and if the cooldown is over
	AIntroActor* IntroActor = Cast<AIntroActor>(OwningActor);
	if (IntroActor && IntroActor->bIsNextNodeAvailable)
	{
		if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
		{
			
			//  set the next dialogue
			IntroActor->SetNextDialogue(NodeID);
			
			return FReply::Handled().ReleaseMouseCapture();
		}
	}

	ATalkableNPC* TalkableNPC = Cast<ATalkableNPC>(OwningActor);
	if (TalkableNPC && TalkableNPC->bIsNextNodeAvailable)
	{
		if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
		{
			//  set the next dialogue
			TalkableNPC->SetNextDialogue(NodeID);
			
			return FReply::Handled().ReleaseMouseCapture();
		}
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UDialogue::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

void UDialogue::SetText(int32 ID, const FText& Speaker, const FText& Text)
{
	NodeID = ID;
	SpeakerBlock->SetText(Speaker);
	TextBlock->SetText(Text);
}

void UDialogue::SetOwningActor(AActor* Actor)
{
	OwningActor = Actor;
}

void UDialogue::SetChoiceBlocksHidden()
{
	ChoiceBlock1->SetVisibility(ESlateVisibility::Collapsed);
	ChoiceBlock2->SetVisibility(ESlateVisibility::Collapsed);
	ChoiceBlock3->SetVisibility(ESlateVisibility::Collapsed);
	ChoiceBlock4->SetVisibility(ESlateVisibility::Collapsed);
}

void UDialogue::SetChoiceBlock(int32 i, int32 ID, const FText& Text) const
{
	switch (i)
	{
	case 0:
		ChoiceBlock1->SetBlock(ID, Text);
		break;
	case 1:
		ChoiceBlock2->SetBlock(ID, Text);
		break;
	case 2:
		ChoiceBlock3->SetBlock(ID, Text);
		break;
	case 3:
		ChoiceBlock4->SetBlock(ID, Text);
		break;
	default:
		break;
	}
}


void UDialogue::SetFocusOnChoiceWidget()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UDialogue::ReleaseFocusOnChoiceWidget()
{
}

void UDialogue::HandleChoiceClicked(int32 ID)
{
	//if there is an owner of this dialogue and if the cooldown is over
	AIntroActor* IntroActor = Cast<AIntroActor>(OwningActor);
	if (IntroActor && IntroActor->bIsNextNodeAvailable)
	{
			// update the NextNodeID based on the chosen Node ID
			 IntroActor->UpdateNextNodeIDByCurrentID(ID);
		
			//  set the next dialogue
			IntroActor->SetNextDialogue(ID);

			SetChoiceBlocksHidden();
	}

	//if there is an owner of this dialogue and if the cooldown is over
	ATalkableNPC* TalkableNPC = Cast<ATalkableNPC>(OwningActor);
	if (TalkableNPC && TalkableNPC->bIsNextNodeAvailable)
	{
		//  set the next dialogue
		TalkableNPC->SetNextDialogue(ID);

		SetChoiceBlocksHidden();
	}
}

void UDialogue::Skip()
{
	AIntroActor* IntroActor = Cast<AIntroActor>(OwningActor);
	if (IntroActor && IntroActor->EndNode)
	{
		IntroActor->SetNextDialogue(IntroActor->EndNode);
	}
}

void UDialogue::SetSkipButtonHidden()
{
	SkipButton->SetVisibility(ESlateVisibility::Collapsed);
}


