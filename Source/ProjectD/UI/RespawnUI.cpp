// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/RespawnUI.h"

#include "DAbilitySystemComponent.h"
#include "DGameInstance.h"
#include "DGameMode.h"
#include "DPlayer.h"
#include "OptionBlock.h"
#include "Components/Button.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerStart.h"
#include "Instances/DPlayerAnimInstance.h"
#include "Kismet/GameplayStatics.h"

void URespawnUI::NativeConstruct()
{
	Super::NativeConstruct();

	RespawnBlock->Button->OnClicked.AddDynamic(this, &URespawnUI::Respawn);
	MainMenuBlock->Button->OnClicked.AddDynamic(this, &URespawnUI::SwitchToLobby);
	ExitBlock->Button->OnClicked.AddDynamic(this, &URespawnUI::Exit);
}

FReply URespawnUI::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void URespawnUI::Respawn()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	/*
	if (PlayerController)
	{
		PlayerController->UnPossess();
	}
	*/
	
	ADPlayer* DPlayer = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (DPlayer)
	{
		DPlayer->SetActorHiddenInGame(true);	// set actor hidden
		DPlayer->Destroy();		// since it is not destroyed immediately
		DPlayer->SetActorEnableCollision(false);
		DPlayer->SetLifeSpan(2.0f);
		UE_LOG(LogTemp, Warning, TEXT("Player Destroyed"));
	}
	
	// set respawnUI collapsed
	SetVisibility(ESlateVisibility::Collapsed);
	
	// input mode to game 			
	FInputModeGameOnly InputMode;
	PlayerController->SetInputMode(InputMode);
	PlayerController->bShowMouseCursor = false;
	
	if (PlayerController)
	{
		FTimerHandle TimerHandle;
		PlayerController->GetWorldTimerManager().SetTimer(TimerHandle,
			FTimerDelegate::CreateLambda([this, PlayerController]()
			{
				FActorSpawnParameters SpawnParameters;
				SpawnParameters.Owner = PlayerController;
				SpawnParameters.Instigator = nullptr;

				ADGameMode* DGameMode = Cast<ADGameMode>(PlayerController->GetWorld()->GetAuthGameMode());
				
				APawn* NewPawn = GetWorld()->SpawnActor<APawn>(DGameMode->DefaultPawnClass, SpawnParameters);
				if (NewPawn)
				{
					PlayerController->Possess(NewPawn);
					AActor* RespawnPoint = GetRespawnPoint(GetWorld());
					if (RespawnPoint)
					{
						NewPawn->SetActorLocation(RespawnPoint->GetActorLocation());
						NewPawn->SetActorRotation(RespawnPoint->GetActorRotation());
					}
				}
				
			}), 2.0f, false);
	}
}

/*void URespawnUI::Respawn()
{
	ADPlayer* DPlayer = Cast<ADPlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (DPlayer)
	{
		// restore max health
		UDAbilitySystemComponent* ASC = Cast<UDAbilitySystemComponent>(DPlayer->GetAbilitySystemComponent());
		if (ASC)
		{
			// TODO
			ASC->MaxHeal();
		}
		
		// move to respawn point
		AActor* RespawnPoint = GetRespawnPoint(GetWorld());
		if (RespawnPoint)
		{
			DPlayer->SetActorLocation(RespawnPoint->GetActorLocation());
			DPlayer->SetActorRotation(RespawnPoint->GetActorRotation());
		}

		// switch anim to default
		UDPlayerAnimInstance* DAnim = Cast<UDPlayerAnimInstance>(DPlayer->GetMesh()->GetAnimInstance());
		if (DAnim)
		{
			DAnim->SetIsDead(false);
		}

		DPlayer->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
		DPlayer->SetActorEnableCollision(true);
		
		// input game mode
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PlayerController)
		{
			PlayerController->SetIgnoreLookInput(false);
			PlayerController->SetIgnoreMoveInput(false);

			// set respawnUI collapsed
			SetVisibility(ESlateVisibility::Collapsed);
			
			FInputModeGameOnly InputMode;
			PlayerController->SetInputMode(InputMode);
			PlayerController->bShowMouseCursor = false;
		}
	}
}*/

void URespawnUI::SwitchToLobby()
{
	UDGameInstance* GI = GetGameInstance<UDGameInstance>();
	if (GI)
	{
		GI->SwitchToMainMenu();
	}
}

void URespawnUI::Exit()
{
	UKismetSystemLibrary::QuitGame(
		this,
		GetWorld()->GetFirstPlayerController(),
		EQuitPreference::Quit,
		true
	);
}

AActor* URespawnUI::GetRespawnPoint(UWorld* World)
{
	TArray<AActor*> PlayerStart;
	//UGameplayStatics::GetAllActorsOfClass(World, APlayerStart::StaticClass(), PlayerStart);
	UGameplayStatics::GetAllActorsOfClass(World, AActor::StaticClass(), PlayerStart);

	for (AActor* Start : PlayerStart)
	{
		if (Start->ActorHasTag("RespawnPoint"))
		{
			return Start;
		}
	}
	return nullptr;
}
