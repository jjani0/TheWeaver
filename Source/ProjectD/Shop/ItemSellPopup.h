// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ItemSellPopup.generated.h"


DECLARE_DELEGATE_OneParam(FOnSellConfirmed, int32)

class UButton;
class UTextBlock;
class UImage;
/**
 * 
 */
UCLASS()
class PROJECTD_API UItemSellPopup : public UUserWidget
{
	GENERATED_BODY()
	
	virtual void NativeConstruct() override;
	
	virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	UPROPERTY(meta = (BindWidget))
	UButton* BackGround;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* NumberBlock;

	UPROPERTY(meta = (BindWidget))
	UButton* ConfirmButton;

public:
	void Init(int32 Num);

	int32 MaxNumItems;
	
	UFUNCTION()
	void ConfirmButtonClicked();

	UPROPERTY()
	int32 NumItemsForSale;
	
	// bind updating player item map (PlayerSystemWidget), earning money (MoneyManager, SaleItemSlot) to this delegate
	// call these functions automatically when the ConfirmButton is clicked
	FOnSellConfirmed OnSellConfirmed;
	
	// The other way - when the widget is popped up, get information of the item
	// ex. Price, Number of items

	UFUNCTION()
	void RemoveWidget();
};
