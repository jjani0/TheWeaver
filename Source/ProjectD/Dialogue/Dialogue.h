// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Dialogue.generated.h"

class UButton;
class UChoiceBlock;
class UVerticalBox;
class UHorizontalBox;
class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDialogue : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	virtual void NativeOnInitialized() override;
	
	virtual FReply NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SpeakerBlock;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextBlock;

	UPROPERTY(meta = (BindWidget))
	UImage* NextArrow;
	
	UPROPERTY()
	AActor* OwningActor;

	UPROPERTY(meta = (BindWidget))
	UChoiceBlock* ChoiceBlock1;

	UPROPERTY(meta = (BindWidget))
	UChoiceBlock* ChoiceBlock2;

	UPROPERTY(meta = (BindWidget))
	UChoiceBlock* ChoiceBlock3;

	UPROPERTY(meta = (BindWidget))
	UChoiceBlock* ChoiceBlock4;
	
	UPROPERTY(meta = (BindWidget))
	UButton* SkipButton;
	
	int32 NodeID;
	
public:
	// which NPC has this dialogue
	void SetOwningActor(AActor* Actor);

	void SetText(int32 ID, const FText& Speaker, const FText& Text);

	// choice block functions
	void SetChoiceBlock(int32 i, int32 ID, const FText& Text) const;

	void SetFocusOnChoiceWidget();

	void SetChoiceBlocksHidden();

	void ReleaseFocusOnChoiceWidget();

	// delegate to inform player's choice to the owning NPC
	UFUNCTION()
	void HandleChoiceClicked(int32 ID);

	UFUNCTION()
	void Skip();

	void SetSkipButtonHidden();
};
