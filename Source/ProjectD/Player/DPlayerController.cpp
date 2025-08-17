// Fill out your copyright notice in the Description page of Project Settings.


#include "DPlayerController.h"
#include "DCharacter.h"
#include "DGameInstance.h"
#include "UI/DStatusBar.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "EnhancedInputComponent.h"
#include "Inventory/Inventory.h"
#include "UI/DSkillQuickSlotHUD.h"
#include "UI/PickupToast/DPickupToastViewer.h"
#include "UI/DUIManager.h"

ADPlayerController::ADPlayerController()
{
	DPlayerTeamId = FGenericTeamId(0);
}

void ADPlayerController::BeginPlay()
{
	Super::BeginPlay();

	DPlayer = Cast<ADPlayer>(GetPawn());
	if (DPlayer)
	{
		PlayerSystemWidget = DPlayer->GetPlayerSystemWidget();
	}
	
	UDGameInstance* DGameInstance = GetGameInstance<UDGameInstance>();
	if (DGameInstance)
	{
		UIManager = DGameInstance->GetUIManager();
		if (UIManager && UIManager->GetMainHUD())
		{
			SkillQuickSlotHUD = UIManager->GetMainHUD()->GetSkillHUD();
			UIManager->GetMainHUD()->InitHUD();
		}
	}
	
	FInputModeGameOnly GameOnlyInputMode;
	SetInputMode(GameOnlyInputMode);

	// HUD 세팅
	if (IsLocalController())
	{
		InitMainHUD();
	}
}

void ADPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(OptionAction, ETriggerEvent::Completed, this, &ADPlayerController::ToggleOnOptionUI);
		EnhancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Completed, this, &ADPlayerController::ToggleOnInventory);
		EnhancedInputComponent->BindAction(RadialQuickSlotAction, ETriggerEvent::Started, this, &ADPlayerController::ViewRadialQuickSlot);
		EnhancedInputComponent->BindAction(RadialQuickSlotAction, ETriggerEvent::Completed, this, &ADPlayerController::HideRadialQuickSlot);
		// EnhancedInputComponent->BindAction(SkillTreeAction, ETriggerEvent::Completed, this, &ADPlayerController::ToggleSkillTree);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &ADPlayerController::InteractWithActor);
		EnhancedInputComponent->BindAction(SwitchSkillSlotsAction, ETriggerEvent::Completed, this, &ADPlayerController::SwitchSkillSlots);
		EnhancedInputComponent->BindAction(QuickSkill1Action, ETriggerEvent::Completed, this, &ADPlayerController::UseQuickSkill1);
		EnhancedInputComponent->BindAction(QuickSkill2Action, ETriggerEvent::Completed, this, &ADPlayerController::UseQuickSkill2);
		EnhancedInputComponent->BindAction(QuickSkill3Action, ETriggerEvent::Completed, this, &ADPlayerController::UseQuickSkill3);
		EnhancedInputComponent->BindAction(QuickSkill4Action, ETriggerEvent::Completed, this, &ADPlayerController::UseQuickSkill4);
	}
}

void ADPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (IsLocalController())
	{
		InitMainHUD();
	}
}

void ADPlayerController::SetControlRotation(const FRotator& NewRotation)
{
	Super::SetControlRotation(NewRotation);

}

void ADPlayerController::SetInterpControlRotation(const FRotator& NewRotation)
{
	bIsRotating = true;
	TargetRotation = NewRotation;
}

void ADPlayerController::ToggleOnOptionUI()
{
	if (UIManager && UIManager->GetMainHUD())
	{
		UIManager->GetMainHUD()->ToggleOnOptionUI();
	}
}

void ADPlayerController::ToggleOnInventory()
{
	PlayerSystemWidget->ToggleInventoryToViewport();
}

void ADPlayerController::ViewRadialQuickSlot()
{
	// 뷰포트 크기 구하기
	int32 ViewportX, ViewportY;
	GetViewportSize(ViewportX, ViewportY);

	// 마우스를 화면 중앙으로 이동
	FVector2D ScreenCenter(ViewportX / 2.f, ViewportY / 2.f);
	SetMouseLocation(ScreenCenter.X, ScreenCenter.Y);

	PlayerSystemWidget->AddRadialQuickSlotToViewport();
}

void ADPlayerController::HideRadialQuickSlot()
{
	PlayerSystemWidget->ExitRadialQuickSlotViewport();
}

void ADPlayerController::ToggleOnSkillTree()
{
	PlayerSystemWidget->ToggleSkillTreeToViewport();
}

void ADPlayerController::InteractWithActor()
{
	PlayerSystemWidget->InteractWithActor();
}

void ADPlayerController::SwitchSkillSlots()
{
	if (SkillQuickSlotHUD)
	{
		SkillQuickSlotHUD->SwitchSkillSlot();
	}
	else
	{
		SkillQuickSlotHUD = UIManager->GetMainHUD()->GetSkillHUD();
		SkillQuickSlotHUD->SwitchSkillSlot();
	}
}

void ADPlayerController::UseQuickSkill1()
{
	if (SkillQuickSlotHUD)
	{
		SkillQuickSlotHUD->ClickSkillQuickSlot(1);
	}
	else
	{
		SkillQuickSlotHUD = UIManager->GetMainHUD()->GetSkillHUD();
		SkillQuickSlotHUD->ClickSkillQuickSlot(1);
	}
}

void ADPlayerController::UseQuickSkill2()
{
	if (SkillQuickSlotHUD)
	{
		SkillQuickSlotHUD->ClickSkillQuickSlot(2);
	}
	else
	{
		SkillQuickSlotHUD = UIManager->GetMainHUD()->GetSkillHUD();
		SkillQuickSlotHUD->ClickSkillQuickSlot(2);
	}
}

void ADPlayerController::UseQuickSkill3()
{
	if (SkillQuickSlotHUD)
	{
		SkillQuickSlotHUD->ClickSkillQuickSlot(3);
	}
	else
	{
		SkillQuickSlotHUD = UIManager->GetMainHUD()->GetSkillHUD();
		SkillQuickSlotHUD->ClickSkillQuickSlot(3);
	}
}

void ADPlayerController::UseQuickSkill4()
{
	if (SkillQuickSlotHUD)
	{
		SkillQuickSlotHUD->ClickSkillQuickSlot(4);
	}
	else
	{
		SkillQuickSlotHUD = UIManager->GetMainHUD()->GetSkillHUD();
		SkillQuickSlotHUD->ClickSkillQuickSlot(4);
	}
}

FGenericTeamId ADPlayerController::GetGenericTeamId() const
{
	return DPlayerTeamId;
}

void ADPlayerController::InitMainHUD() const
{
	ADCharacter* MyCharacter = Cast<ADCharacter>(GetPawn());
	UDGameInstance* GameInstance = GetGameInstance<UDGameInstance>();
	if (MyCharacter && GameInstance)
	{
		if (UIManager)
		{
			UIManager->Initialize(GetWorld());
			UIManager->SetAbilitySystemComponent(MyCharacter);

			// 숨기고 실행 한 경우.
			UIManager->SetVisibleMainHUD(!GameInstance->bHideUI);
			//UIManager->SetVisibleMainHUD(true);

			// bind respawn UI func to delegate
			UIManager->BindRespawnUIDelegate();
			
		}
	}
}


void ADPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsRotating)
	{
		FRotator CurRotation = GetControlRotation();
		FRotator NewRotation = FMath::RInterpTo(CurRotation, TargetRotation, DeltaTime, RotatingSpeed);

		if (NewRotation.Equals(TargetRotation, 3.f))
		{
			NewRotation = TargetRotation;
			bIsRotating = false;
		}
		SetControlRotation(NewRotation);
	}
}
