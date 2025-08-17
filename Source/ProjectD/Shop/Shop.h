// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Shop.generated.h"


class UTextBlock;
class UWidgetSwitcher;
class UButton;
class UItemDescription;
class UInventoryGrid;
class UUniformGridPanel;

UCLASS()
class PROJECTD_API UShop : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

public:
	void Init();
	
	UPROPERTY(meta = (BindWidget))
	UInventoryGrid* PurchaseGrid;

	UPROPERTY(meta = (BindWidget))
	UInventoryGrid* SaleGrid;

	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* WidgetSwitcher;
	
	UPROPERTY(meta = (BindWidget))
	UButton* PurchaseTab;
	
	UPROPERTY(meta = (BindWidget))
	UButton* SaleTab;
	
	UPROPERTY(meta = (BindWidget))
	UItemDescription* ItemDescription;

	UPROPERTY(meta = (BindWidget))
	UButton* ExitButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MoneyBlock;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RowNum = 4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ColumnNum = 6;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* ShopDataTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class UItemSlot> ItemSlotClass;

	UFUNCTION()
	void SwitchPurchaseTab();

	UFUNCTION()
	void SwitchSaleTab();
	
	UFUNCTION()
	void ExitShop();

public:
	UPROPERTY()
	AActor* OwnerActor;

	void SetOwnerActor(AActor* Actor);

	void UpdateMoneyBlock(int32 NewMoney);
};
