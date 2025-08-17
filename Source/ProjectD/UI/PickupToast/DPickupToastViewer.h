// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DPickupToastViewer.generated.h"

class UVerticalBox;
class UDPickupToast;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDPickupToastViewer  : public UUserWidget
{
	GENERATED_BODY()

	int TIndex = 50;
protected:
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* Viewer;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDPickupToast> Toast;

	virtual void NativeConstruct() override;
	
public:
	UFUNCTION(blueprintCallable, Category = "DPickupToastViewer")
	void AddItemToast(FName ItemID, int Count = 1);
	
};
