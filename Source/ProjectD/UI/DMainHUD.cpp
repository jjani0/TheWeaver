// Fill out your copyright notice in the Description page of Project Settings.


#include "DMainHUD.h"

#include "DBossStatusBar.h"
#include "PickupToast/DPickupToastViewer.h"
#include "DStatusBar.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "DSkillQuickSlotHUD.h"
#include "OptionUI.h"
#include "Kismet/GameplayStatics.h"

void UDMainHUD::NativeConstruct()
{
	Super::NativeConstruct();

	if (OptionUI)
	{
		OptionUI->SetVisibility(ESlateVisibility::Collapsed);
		RespawnUI->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UDMainHUD::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);

	if (PlayerStatusBar)
	{
		PlayerStatusBar->SetAbilitySystemComponent(InOwner);
		SkillQuickSlotHUD->SetAbilitySystemComponent(InOwner);
	}

}

void UDMainHUD::BindRespawnUIDelegate()
{
	ADPlayer* DPlayer = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (DPlayer)
	{
		DPlayer->OnPlayerDead.AddDynamic(this, &UDMainHUD::BindToggleOnRespawnUI);
	}
}

void UDMainHUD::InitHUD()
{
	if (ToastViewer) ToastViewer->SetVisibility(ESlateVisibility::Collapsed);
	if (PlayerStatusBar) PlayerStatusBar->SetVisibility(ESlateVisibility::Visible);
	if (BossStatusBar) BossStatusBar->SetVisibility(ESlateVisibility::Collapsed);
	if (SkillQuickSlotHUD) SkillQuickSlotHUD->SetVisibility(ESlateVisibility::Visible);
	if (OptionUI) OptionUI->SetVisibility(ESlateVisibility::Collapsed);
	if (RespawnUI) RespawnUI->SetVisibility(ESlateVisibility::Collapsed);
}

void UDMainHUD::ShowToast(FName ItemID, int ItemCount)
{
	if (!ToastViewer) return;

	ToastViewer->AddItemToast(ItemID, ItemCount);
}

void UDMainHUD::SetBoss(AActor* InActor)
{
	if (BossStatusBar)
	{
		BossStatusBar->SetAbilitySystemComponent(InActor);
	}
}

void UDMainHUD::ToggleOnOptionUI()
{
	if (OptionUI && !OptionUI->IsVisible())
	{
		OptionUI->SetVisibility(ESlateVisibility::Visible);
		
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			// UI mode
			FInputModeUIOnly Input;
			Input.SetWidgetToFocus(OptionUI->TakeWidget());
			Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			OptionUI->SetIsFocusable(true);  
			PlayerController->SetInputMode(Input);
			PlayerController->bShowMouseCursor = true;
		}
	}
}

void UDMainHUD::BindToggleOnRespawnUI()
{
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UDMainHUD::ToggleOnRespawnUI, 2.0f, false);
}

void UDMainHUD::ToggleOnRespawnUI()
{
	if (RespawnUI)
	{
		RespawnUI->SetVisibility(ESlateVisibility::Visible);
		
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (PlayerController)
		{
			// UI mode
			FInputModeUIOnly Input;
			Input.SetWidgetToFocus(RespawnUI->TakeWidget());
			Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			RespawnUI->SetIsFocusable(true);
			PlayerController->SetInputMode(Input);
			PlayerController->bShowMouseCursor = true;
		}
	}
}

void UDMainHUD::ToggleCommandList()
{
	if (CommandList)
	{
		CommandList->SetVisibility(CommandList->IsVisible()? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	}
}

UDSkillQuickSlotHUD* UDMainHUD::GetSkillHUD()
{
	if (SkillQuickSlotHUD)
	{
		return SkillQuickSlotHUD;
	}
	return nullptr;
}

FReply UDMainHUD::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{

		// ESC 키를 "소모"함
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
