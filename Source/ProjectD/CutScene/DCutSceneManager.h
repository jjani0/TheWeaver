// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MediaPlayer.h"
#include "MediaSoundComponent.h"
#include "MediaTexture.h"
#include "LevelSequence.h"
#include "Camera/CameraActor.h"
#include "GameFramework/Character.h"
#include "Blueprint/UserWidget.h"
#include "DCutSceneManager.generated.h"

class ULevelSequencePlayer;
class UDCutsceneHUDWidget;

UENUM(BlueprintType)
enum class ECutsceneStepType : uint8
{
	Media,
	Sequence,
	SequenceWithPC,
	TransitionToGameplay
};

USTRUCT(BlueprintType)
struct FCutsceneStep
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ECutsceneStepType StepType = ECutsceneStepType::Sequence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ULevelSequence* SequenceAsset = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMediaSource* MediaSource = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ACameraActor* CutsceneCamera = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bBlockInput = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHideUI = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bAutoProceed = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bForceEnd = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DelayBeforeNextStep = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AActor*> TargetActors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bPlayerCharacterAutoMove = false;
};

UCLASS()
class PROJECTD_API ADCutSceneManager : public AActor
{
	GENERATED_BODY()

public:
	ADCutSceneManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UDCutsceneHUDWidget> CutsceneHUDClass;
	
	bool bIsSkipHeld=false, bIsSkipping=false;
	float SkipHoldTime=0.f, SkipRequiredTime=1.f;

protected:
	virtual void BeginPlay() override;
	
	int32 CurrentStepIndex;

	UPROPERTY()
	ULevelSequencePlayer* CurrentSequencePlayer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	UMediaPlayer* MediaPlayer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	UMediaTexture* MediaTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	TSubclassOf<UUserWidget> MediaWidgetClass;

	UPROPERTY(VisibleAnywhere, Category="Cutscene|Media")
	UMediaSoundComponent* MediaSound = nullptr;
	
	UPROPERTY()
	UUserWidget* CutsceneMediaWidget;

	UPROPERTY()
	APlayerController* CachedPlayerController;

	UPROPERTY()
	FTimerHandle UIRevealTimer;
	
	// UPROPERTY()
	// UInputMappingContext* DefaultMappingContext;

	UPROPERTY()
	ACharacter* CachedPlayerCharacter;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	FVector InitialLocation = {0, 0, 0};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	FRotator InitialRotation = {0, 0, 0};

	UPROPERTY()
	AActor* OriginalViewTarget;

	bool bIsPlayingCutscene;
	bool bWasUIVisible;
	
	UFUNCTION()
	void HandleMediaOpened(FString OpenedUrl);

	UFUNCTION()
	void HandleMediaFailed(FString FailedUrl);

	UFUNCTION(BlueprintCallable, Category = "Cutscene")
	void SkipCutscene();

	UFUNCTION()
	void CleanPrimaryCutscene();
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	TArray<FCutsceneStep> CutsceneSteps;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	UDCutsceneHUDWidget* CutsceneHUD = nullptr;
	
	UFUNCTION(BlueprintCallable)
	void PlayCutscene();

	UFUNCTION(BlueprintCallable)
	void PlayStep(int32 StepIndex);

	UFUNCTION(BlueprintCallable)
	void HandleSequenceFinished();
	
	UFUNCTION(BlueprintCallable)
	void HandleMediaEnd();

	UFUNCTION(BlueprintCallable)
	void ProceedToNextStep();

	void RestorePlayerState();

	UFUNCTION(BlueprintCallable)
	void OnFadeOutFinished_Handler();

	UFUNCTION(BlueprintCallable)
	void OnFadeInFinished_Handler();

	UFUNCTION(BlueprintCallable)
	void OnLetterboxOut_Handler();
	
	UFUNCTION()
    void ClearCutsceneUI();

	UFUNCTION(BlueprintCallable, Category = "Cutscene")
	ACharacter* GetPlayerCharacter() const { return CachedPlayerCharacter; }

	UFUNCTION()
	void SetMainHUDVisible();
};
