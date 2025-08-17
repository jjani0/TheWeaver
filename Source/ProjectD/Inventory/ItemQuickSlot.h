// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/ItemSlot.h"
#include "ItemQuickSlot.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UItemQuickSlot : public UItemSlot
{
	GENERATED_BODY()

protected:
	
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	UPROPERTY(meta = (BindWidget))
	UImage* IMG_BackGround;

public:
	UFUNCTION()
	void CheckMouseEnterInQuickSlot();
};
