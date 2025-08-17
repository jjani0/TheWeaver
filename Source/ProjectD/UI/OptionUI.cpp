// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/OptionUI.h"

#include "DGameInstance.h"
#include "OptionBlock.h"
#include "SettingsUI.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"



void UOptionUI::NativeConstruct()
{
	Super::NativeConstruct();

	MainMenuBlock->Button->OnClicked.AddDynamic(this, &UOptionUI::SwitchToMainMenu);
	SettingsBlock->Button->OnClicked.AddDynamic(this, &UOptionUI::ToggleSettings);
	ExitBlock->Button->OnClicked.AddDynamic(this, &UOptionUI::Exit);

	SettingsUI->SetVisibility(ESlateVisibility::Collapsed);
}

FReply UOptionUI::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::O || InKeyEvent.GetKey() == EKeys::Escape)
	{
		SetVisibility(ESlateVisibility::Collapsed);
		
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			FInputModeGameOnly Input;
			PlayerController->SetInputMode(Input);
		
			PlayerController->bShowMouseCursor = false;
		}

		return FReply::Handled();
	}
	
	return FReply::Unhandled();
}

FReply UOptionUI::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SetKeyboardFocus();
	return FReply::Handled();
}

void UOptionUI::SwitchToMainMenu()
{
	// create loading screen widget
	UDGameInstance* GI = GetGameInstance<UDGameInstance>();
	if (GI)
	{
		GI->SwitchToMainMenu();
	}
}

void UOptionUI::ToggleSettings()
{
	SettingsUI->SetVisibility(ESlateVisibility::Visible);
}

void UOptionUI::Exit()
{
	UKismetSystemLibrary::QuitGame(
	this,
	GetWorld()->GetFirstPlayerController(),
	EQuitPreference::Quit,
	true
	);
}

void UOptionUI::ToggleOff()
{
	SetVisibility(ESlateVisibility::Collapsed);
		
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		FInputModeGameOnly Input;
		PlayerController->SetInputMode(Input);
		
		PlayerController->bShowMouseCursor = false;
	}
}
