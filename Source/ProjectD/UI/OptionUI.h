// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OptionUI.generated.h"

class USettingsUI;
class UOptionBlock;
/**
 * 
 */
UCLASS()
class PROJECTD_API UOptionUI : public UUserWidget
{
	GENERATED_BODY()
	
	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
public:
	UPROPERTY(meta=(BindWidget), BlueprintReadWrite)
	UOptionBlock* MainMenuBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UOptionBlock* SettingsBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UOptionBlock* ExitBlock;

	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	USettingsUI* SettingsUI;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UUserWidget> LoadingScreenClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName NewLevel;
	
public:
	UFUNCTION()
	void SwitchToMainMenu();

	UFUNCTION()
	void ToggleSettings();
	
	UFUNCTION()
	void Exit();

	UFUNCTION(BlueprintCallable)
	void ToggleOff();
};
