// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemDescription.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class PROJECTD_API UItemDescription : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemDescription;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Value;

public:
	UFUNCTION()
	void SetItemDescription(FText Text);

	UFUNCTION()
	void SetItemPrice(FText Text);
};
