// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DPickupToast.generated.h"

class UImage;
class URichTextBlock;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDPickupToast : public UUserWidget
{
	GENERATED_BODY()

protected:
	UFUNCTION()
	void OnFadeOutFinished();

	
public:
	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	UPROPERTY(meta = (BindWidget))
	URichTextBlock* ItemName;

	UPROPERTY(meta = (BindWidget))
	URichTextBlock* ItemCount;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FadeOutAnim;

	FWidgetAnimationDynamicEvent FadeOutFinished;


	void FadeOutAndRemove();
};
