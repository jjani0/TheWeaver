// Fill out your copyright notice in the Description page of Project Settings.


#include "DGameInstance.h"

#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "SkillTree/SkillData.h"


void UDGameInstance::Init()
{
	Super::Init();
}

bool UDGameInstance::GetSkillData(int SkillID, FSkillData& OutSkillData)
{
	FSkillData* SkillData = nullptr;
	SkillData = SkillTable->FindRow<FSkillData>(FName(FString::FromInt(SkillID)), TEXT("SkillData FindRow"));
	if (SkillData)
	{
		OutSkillData = *SkillData;
		return true;
	}
	return false;
}

bool UDGameInstance::GetItemData(FName ItemID, FItemData& OutItemData)
{
	FItemData* Data = nullptr;
	Data = ItemTable->FindRow<FItemData>(ItemID, TEXT("ItemData FindRow"));
	if (Data)
	{
		OutItemData = *Data;
		return true;
	}
	return false;
}

void UDGameInstance::SetLoadingScreen(UUserWidget* NewWidget)
{
	if (!LoadingScreen && LoadingScreenClass)
	{
		LoadingScreen = CreateWidget<UUserWidget>(this, LoadingScreenClass);
	}
	LoadingScreen->AddToViewport();
}

void UDGameInstance::RemoveLoadingScreen(UUserWidget* NewWidget)
{
	LoadingScreen->RemoveFromParent();
}

void UDGameInstance::SwitchToMainMenu()
{
	if (!LoadingScreen && LoadingScreenClass)
	{
		LoadingScreen = CreateWidget<UUserWidget>(this, LoadingScreenClass);
	}
	LoadingScreen->AddToViewport();

	// set timer and change level
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]()-> void
	{
		UGameplayStatics::OpenLevel(GetWorld(), MainMenuLevel);
	}, 1.f, false);
}

void UDGameInstance::SwitchToMainGame()
{
	if (!LoadingScreen && LoadingScreenClass)
	{
		LoadingScreen = CreateWidget<UUserWidget>(this, LoadingScreenClass);
	}
	LoadingScreen->AddToViewport();

	// set timer and change level
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]()-> void
	{
		UGameplayStatics::OpenLevel(GetWorld(), MainGameLevel);
	}, 1.f, false);
}

/*// set the existing UI invisible
UDUIManager* UIManager = GetGameInstance<UDGameInstance>()->GetUIManager();
if (UIManager)
{
	UIManager->SetVisibleMainHUD(false);
}*/
