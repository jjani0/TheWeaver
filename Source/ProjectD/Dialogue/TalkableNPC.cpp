// Fill out your copyright notice in the Description page of Project Settings.


#include "Dialogue/TalkableNPC.h"

#include "DGameInstance.h"
#include "Dialogue.h"
#include "DialogueData.h"
#include "DPlayer.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/DPlayerSystemWidget.h"
#include "Kismet/GameplayStatics.h"
#include "UI/DSkillQuickSlotHUD.h"

struct FDialogueData;
// Sets default values
ATalkableNPC::ATalkableNPC()
{
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("StaticMesh"));
	SkeletalMesh->SetupAttachment(CollisionSphere);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(SkeletalMesh);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
}

void ATalkableNPC::BeginPlay()
{
	Super::BeginPlay();
	
}

void ATalkableNPC::Interact()
{
	Super::Interact();

	SwitchCameraToNPC();
	HideExistingUI();
	StartDialogue();
}

void ATalkableNPC::StartDialogue()
{
	CreateAndFocusOnWidget();
	Dialogue->SetSkipButtonHidden();
	
	if (bHasMetPlayer == false)
	{
		// set first text from the data table
		if (DialogueDataTable)
		{
			SetDialogue(StartNodeID);
		}
		bHasMetPlayer = true;
	}
	else
	{
		SetDialogue(NodeIDAlreadyMet);
	}
}


// this function is called within Dialogue UI
void ATalkableNPC::SetNextDialogue(int32 ID)
{
	const FDialogueData* Data = DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(ID)), TEXT(""));
	if (Data)
	{
		NextNodes = Data->NextNodeID;
		// whether next node is a choice or not
		if (NextNodes.Num() == 1)
		{
			int32 NextNode = NextNodes[0];
			if (NextNode != -1)		// get next node data and update dialogue
			{
				SetDialogue(NextNode);
			}
			else	// if it is the last node
			{
				RemoveWidgetAndReturnToGame();
			}
		}
		else
		{
			MultipleChoiceDialogue(ID);
		}
	}
}

void ATalkableNPC::HideExistingUI()
{
	// hide any other visible UI
	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), Widgets, UUserWidget::StaticClass(), false);
	for (UUserWidget* Widget : Widgets)
	{
		if (Widget && Widget->IsInViewport())
		{
			Widget->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void ATalkableNPC::SwitchCameraToNPC()
{
	// set camera direction toward the player
	FVector Location;
	FRotator Rotation;
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	PlayerController->GetPlayerViewPoint(Location, Rotation);
	SpringArm->SetWorldRotation(Rotation);

	// set NPC direction toward the player
	FRotator NewRotation = FRotator(0, Rotation.Yaw - 270, 0);
	SetActorRotation(NewRotation);
	
	// switch camera
	PlayerController->SetViewTargetWithBlend(this, 0.5f);
}

void ATalkableNPC::SetNextNodeAvailable()
{
	bIsNextNodeAvailable = true;
}

void ATalkableNPC::SetDialogue(int32 ID)
{
	const FDialogueData* Data = DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(ID)), TEXT(""));
	if (Data)
	{
		// set text and update next data
		Dialogue->SetText(ID, Data->NPC_KorName, Data->KorText);

		// check the checkpoint
		CheckPoints(ID);
		
		// set cool down
		bIsNextNodeAvailable = false;
		GetWorldTimerManager().SetTimer(CooldownTimerHandle, this,
			&ATalkableNPC::SetNextNodeAvailable, NextNodeCooldown, false);
	}
}

void ATalkableNPC::SetChoicesBlock(TArray<int32> IDs) const
{
	//// reset the widget focus only to the choices block
	//Dialogue->SetVisibility(ESlateVisibility::HitTestInvisible);
	for (int i = 0; i < IDs.Num(); i++)
	{
		const int32 NodeID = IDs[i];
		const FDialogueData* Data = DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(NodeID)), TEXT(""));
		if (Data)
		{
			Dialogue->SetChoiceBlock(i, Data->NodeID, Data->KorText);
		}
	}
}

void ATalkableNPC::CreateAndFocusOnWidget()
{
	// create widget and start conversation
	if (DialogueClass)
	{
		Dialogue = Cast<UDialogue>(CreateWidget<UUserWidget>(GetWorld(), DialogueClass));
		if (Dialogue)
		{
			Dialogue->SetOwningActor(this);
			Dialogue->AddToViewport(1100);
			InteractWidget->SetVisibility(false);
		}
	}

	// input mode to UI
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		FInputModeUIOnly Input;
		Input.SetWidgetToFocus(Dialogue->TakeWidget());
		Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PlayerController->SetInputMode(Input);
		PlayerController->bShowMouseCursor = true;
		Dialogue->SetIsFocusable(true);
	}
}

void ATalkableNPC::RemoveWidgetAndReturnToGame()
{
	// remove dialogue
	Dialogue->RemoveFromParent();

	// reset camera
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	PlayerController->SetViewTargetWithBlend(PlayerController->GetPawn(), 0.5f);

	// set input mode to game
	FInputModeGameOnly Input;
	PlayerController->SetInputMode(Input);
	PlayerController->bShowMouseCursor = false;

	UDUIManager* UIManager = GetGameInstance<UDGameInstance>()->GetUIManager();
	if (UIManager) UIManager->SetVisibleMainHUD(true);
}

void ATalkableNPC::MultipleChoiceDialogue(int32 ID)
{
}


void ATalkableNPC::CheckPoints(int32 ID)
{
}

