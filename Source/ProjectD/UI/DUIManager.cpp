// Fill out your copyright notice in the Description page of Project Settings.


#include "DUIManager.h"
#include "DMainHUD.h"

#include "Blueprint/UserWidget.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "Kismet/GameplayStatics.h"

void UDUIManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

}

bool UDUIManager::ShouldCreateSubsystem(UObject* Outer) const
{
	TArray<UClass*> ChildClasses;
	GetDerivedClasses(GetClass(), ChildClasses, false);

	// 최종 자식 클래스만 생성 하도록
	return ChildClasses.Num() == 0;
}

void UDUIManager::Initialize(UWorld* World)
{
	// if (!MainHUDClass || !World)
	// {
	// 	DLOG_ERROR(TEXT("UDUIManager::Initialize MainHUDClass or World is invalid"));
	// 	return;
	// }
	
	// if (!MainHUD)
	// {
	// 	MainHUD = CreateWidget<UDMainHUD>(World, MainHUDClass);
		if (MainHUD)
		{
			MainHUD->AddToViewport();
		}
	//}
}

void UDUIManager::ShowToast(FName ItemID, int ItemCount)
{
	if (MainHUD)
	{
		MainHUD->ShowToast(ItemID, ItemCount);
	}
}

void UDUIManager::SetVisibleMainHUD(bool Visible)
{
	if (MainHUD)
	{
		MainHUD->SetVisibility(Visible? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UDUIManager::SetBoss(AActor* Boss)
{
	if (MainHUD)
	{
		MainHUD->SetBoss(Boss);
	}
}

void UDUIManager::SetAbilitySystemComponent(AActor* InOwner)
{
	if (MainHUD)
	{
		MainHUD->SetAbilitySystemComponent(InOwner);
	}
}

void UDUIManager::BindRespawnUIDelegate()
{
	if (MainHUD)
	{
		MainHUD->BindRespawnUIDelegate();
	}
}

