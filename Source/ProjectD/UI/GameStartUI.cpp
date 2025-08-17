// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GameStartUI.h"

#include "DGameInstance.h"
#include "OptionBlock.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UGameStartUI::NativeConstruct()
{
	Super::NativeConstruct();

	StartBlock->Button->OnClicked.AddDynamic(this, &UGameStartUI::SwitchLevel);
	ExitBlock->Button->OnClicked.AddDynamic(this, &UGameStartUI::Exit);

	
	/*TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), Widgets, UUserWidget::StaticClass(), false);
	for (UUserWidget* Widget : Widgets)
	{
		if (Widget && Widget->IsInViewport())
		{
			//Widget->SetVisibility(ESlateVisibility::Collapsed);
			Widget->RemoveFromParent();
		}
	}*/
}

void UGameStartUI::SwitchLevel()
{
	if (LoadingScreenClass && NewLevel.IsValid())
	{
		UDGameInstance* GI = GetGameInstance<UDGameInstance>();
		if (GI)
		{
			UUserWidget* LoadingScreen = CreateWidget<UUserWidget>(GI, LoadingScreenClass);
			GI->SetLoadingScreen(LoadingScreen);
		}

		FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]()-> void
		{
			UGameplayStatics::OpenLevel(GetWorld(), NewLevel);
		}, 1.f, false);
	}
}

void UGameStartUI::Exit()
{
	UKismetSystemLibrary::QuitGame(
		this,
		GetWorld()->GetFirstPlayerController(),
		EQuitPreference::Quit,
		true
		);
}
