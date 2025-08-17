// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RadialQuickSlot.generated.h"

class UItemQuickSlot;
class UItemSlot;
/**
 * 
 */
UCLASS()
class PROJECTD_API URadialQuickSlot : public UUserWidget
{
	GENERATED_BODY()


	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UItemQuickSlot* QuickSlot1;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UItemQuickSlot* QuickSlot2;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UItemQuickSlot* QuickSlot3;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UItemQuickSlot* QuickSlot4;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UItemQuickSlot* QuickSlot5;

	TArray<UItemQuickSlot*> QuickSlots;

public:

};