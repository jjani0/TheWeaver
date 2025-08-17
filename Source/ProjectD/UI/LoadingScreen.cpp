// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/LoadingScreen.h"

#include "DGameInstance.h"
#include "Kismet/GameplayStatics.h"

void ULoadingScreen::SwitchLevel()
{
	if (NewLevel.IsValid())
	{
		UDGameInstance* GI = GetGameInstance<UDGameInstance>();
		if (GI)
		{
			GI->SetLoadingScreen(this);
		}

		FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]()-> void
		{
			UGameplayStatics::OpenLevel(GetWorld(), NewLevel);
		}, 1.f, false);
	}
}
