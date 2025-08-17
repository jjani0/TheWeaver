// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChoiceBlock.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChoiceClicked, int32, ID);

class UTextBlock;
class UImage;
class UOverlay;
/**
 * 
 */
UCLASS()
class PROJECTD_API UChoiceBlock : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;
	
	// when the widget is hovered over
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	// when the widget is clicked
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	UPROPERTY(meta = (BindWidget))
	UOverlay* Overlay;
	
	UPROPERTY(meta = (BindWidget))
	UImage* Image;

	UPROPERTY(meta = (BindWidget))
	UImage* HoverImage;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextBlock;

public:
	UPROPERTY(BlueprintAssignable)
	FOnChoiceClicked OnChoiceClicked;
	
	int32 NodeID;
	int32 NextNodeID;
	
	UPROPERTY()
	AActor* OwnerWidget;

	void SetBlock(int32 ID, const FText& Text);
};
