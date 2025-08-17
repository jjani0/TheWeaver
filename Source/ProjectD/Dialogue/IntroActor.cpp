// Fill out your copyright notice in the Description page of Project Settings.


#include "Dialogue/IntroActor.h"

#include "DGameInstance.h"
#include "DialogueData.h"
#include "MaterialHLSLTree.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Dialogue/Dialogue.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UI/LoadingScreen.h"

// Sets default values
AIntroActor::AIntroActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// time for being opacity 1.0 -> (1.0 * TimerInRate / OpacityInRate) 
	OpacityProgress = 0.0f;
	OpacityInRate = 0.01f;
	TimerInRate = 0.05f;
	
	NextNodeCooldown = 1.0f;
	bIsNextNodeAvailable = false;
	
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	RootComponent = Capsule;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);

	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Niagara"));
	NiagaraComponent->SetupAttachment(Mesh);
	
}

// Called when the game starts or when spawned
void AIntroActor::BeginPlay()
{
	Super::BeginPlay();
	
	HidePlayerUI();

	CreateDialogueWidget();
	
	// switch camera
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		PlayerController->SetViewTargetWithBlend(this, 0.0f);
	}
	
	DynamicMaterial = Mesh->CreateAndSetMaterialInstanceDynamic(0);
	if (DynamicMaterial)
	{
		DynamicMaterial->SetScalarParameterValue("Opacity", 0.0f);
	}
	
	OpacityProgress = 0.0f;
	// make the actor visible gradually
	GetWorldTimerManager().SetTimer(
		OpacityTimerHandle, this, &AIntroActor::AddOpacity, TimerInRate, true);
	
}

// Called every frame
void AIntroActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AIntroActor::GraduallyChangeOpacity()
{
	// init opacity, set actor opacity 0 // Dynamic: can change material variable during runtime
	DynamicMaterial = Mesh->CreateAndSetMaterialInstanceDynamic(0);
	if (DynamicMaterial)
	{
		DynamicMaterial->SetScalarParameterValue("Opacity", 0.0f);
	}

	OpacityProgress = 0.0f;
	// make the actor visible gradually
	GetWorldTimerManager().SetTimer(
		OpacityTimerHandle, this, &AIntroActor::AddOpacity, TimerInRate, true);
}

void AIntroActor::AddOpacity()
{
	// time for being 1.0 -> (1.0 * TimerInRate / OpacityInRate) 
	OpacityProgress += OpacityInRate;
	if (OpacityProgress <= 1.0f)
	{
		DynamicMaterial->SetScalarParameterValue("Opacity", OpacityProgress);
	}
	else
	{
		// after this actor became totally visible, start dialogue 
		GetWorldTimerManager().ClearTimer(OpacityTimerHandle);
		Dialogue->SetVisibility(ESlateVisibility::Visible);
		if (!bIsDialogueStarted) StartDialogue();
	}
}

void AIntroActor::StartDialogue()
{
	if (DialogueDataTable)
	{
		// set first text from the data table
		SetDialogueAndUpdateNextNode(StartNode);
	}
	bIsDialogueStarted = true;
}

// this function will be called if the player clicks RMB or space bar
void AIntroActor::SetNextDialogue(int32 ID)
{
	const FDialogueData* Data = DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(ID)), TEXT(""));
	if (Data)
	{
		NextNodes = Data->NextNodeID;
		// whether next node is a choice or not
		if (NextNodes.Num() == 1)
		{
			// get next node data and update dialogue
			int32 NextNode = NextNodes[0];
			if (NextNode != -1)
			{
				SetDialogueAndUpdateNextNode(NextNode);
			}
			else	// if it is the last node
			{
				Dialogue->RemoveFromParent();
				LoadingAndOpenLevel();
			}
		}
		else
		{
			// set focus only on the choice widget
			SetChoicesBlock(NextNodes);
		}
	}
}

void AIntroActor::HidePlayerUI()
{
	// hide any other visible UI
	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(GetWorld(), Widgets, UUserWidget::StaticClass(), true);
	for (UUserWidget* Widget : Widgets)
	{
		if (Widget && Widget->IsInViewport())
		{
			Widget->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void AIntroActor::SetNextNodeAvailable()
{
	bIsNextNodeAvailable = true;
	GetWorldTimerManager().ClearTimer(CooldownTimerHandle);
}

void AIntroActor::SetDialogueAndUpdateNextNode(int32 ID)
{
	const FDialogueData* Data = DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(ID)), TEXT(""));
	if (Data)
	{
		//Dialogue->SetVisibility(ESlateVisibility::Visible);

		// change niagara FX
		if (UNiagaraSystem** Aura = StoneAuras.Find(ID))
		{
			NiagaraComponent->SetAsset(*Aura);
			NiagaraComponent->ReinitializeSystem();
		}

		// if the material exists, change the actor's material
		if (UMaterialInterface** NewMaterial = StoneMaterials.Find(ID))
		{
			Dialogue->SetVisibility(ESlateVisibility::Collapsed);

			Mesh->SetMaterial(0, *NewMaterial);
			DynamicMaterial = Mesh->CreateAndSetMaterialInstanceDynamic(0);
			if (DynamicMaterial)
			{
				DynamicMaterial->SetScalarParameterValue("Opacity", 0.0f);
			}

			
			OpacityProgress = 0.0f;
			// make the actor visible gradually
			GetWorldTimerManager().SetTimer(
				OpacityTimerHandle, this, &AIntroActor::AddOpacity, TimerInRate, true);
			
		}
		
		// set text and update next data
		Dialogue->SetText(ID, Data->NPC_KorName, Data->KorText);
		NextNodes = Data->NextNodeID;
		
		// set cool down
		bIsNextNodeAvailable = false;
		GetWorldTimerManager().SetTimer(CooldownTimerHandle, this,
			&AIntroActor::SetNextNodeAvailable, NextNodeCooldown, false);
	}
}

void AIntroActor::SetChoicesBlock(TArray<int32> IDs) const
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

void AIntroActor::UpdateNextNodeIDByCurrentID(int32 ID)
{
	const FDialogueData* Data =
		DialogueDataTable->FindRow<FDialogueData>(FName(*FString::FromInt(ID)), TEXT(""));
	if (Data)
	{
		NextNodes = Data->NextNodeID;
	}
}

void AIntroActor::LoadingAndOpenLevel()
{
	UDGameInstance* GI = GetGameInstance<UDGameInstance>();
	if (GI)
	{
		GI->SwitchToMainGame();
	}
}

void AIntroActor::CreateDialogueWidget()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		PlayerController->SetViewTargetWithBlend(this, 0.0f);
		
		// create widget
		if (DialogueClass)
		{
			Dialogue = CreateWidget<UDialogue>(GetWorld(), DialogueClass);
			Dialogue->SetOwningActor(this);
			Dialogue->AddToViewport(1100);
			
			// input mode
			Dialogue->SetIsFocusable(true);
			FInputModeUIOnly Input;
			Input.SetWidgetToFocus(Dialogue->TakeWidget());
			Input.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
			PlayerController->SetInputMode(Input);
			PlayerController->bShowMouseCursor = true;
			FSlateApplication::Get().SetKeyboardFocus(Dialogue->TakeWidget(), EFocusCause::SetDirectly);

			Dialogue->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

