// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interactable/InteractableActor.h"
#include "Interfaces/Interact.h"
#include "TalkableNPC.generated.h"

class UDialogue;
class UCameraComponent;
class USpringArmComponent;

UCLASS()
class PROJECTD_API ATalkableNPC : public AInteractableActor
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATalkableNPC();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USpringArmComponent* SpringArm;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCameraComponent* Camera;

	// NPC has the dialogue, not the UI, UI is only for viewer
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DialogueDataTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UDialogue> DialogueClass;
	
	virtual void Interact() override;

	UPROPERTY()
	UDialogue* Dialogue;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 StartNodeID;

	TArray<int32> NextNodes;
	bool bIsNextNodeAvailable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NextNodeCooldown;

	// cannot use since UPROPERTY variables are in the structure
	//FIntroDialogueData Data;
	
public:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// MVC M: DataTable V: Diagloue C: IntroActor
	UFUNCTION(BlueprintCallable)
	void StartDialogue();

	// for displaying the next text
	// better to keep the key (key-value) all the time
	UFUNCTION(BlueprintCallable)
	virtual void SetNextDialogue(int32 ID);
	
	UFUNCTION(BlueprintCallable)
	void HideExistingUI();

	FTimerHandle CooldownTimerHandle;

	void SwitchCameraToNPC();
	
	UFUNCTION()
	void SetNextNodeAvailable();

	virtual void SetDialogue(int32 ID);

	void SetChoicesBlock(TArray<int32> IDs) const;

	void CreateAndFocusOnWidget();

	void RemoveWidgetAndReturnToGame();

	virtual void MultipleChoiceDialogue(int32 ID);

	virtual void CheckPoints(int32 ID);
	
public:
	bool bHasMetPlayer = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NodeIDAlreadyMet;
};
