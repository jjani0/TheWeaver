// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DialogueData.h"
#include "GameFramework/Actor.h"
#include "IntroActor.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;
class ULoadingScreen;
struct FDialogueData;
class UCapsuleComponent;
class UDialogue;

UCLASS()
class PROJECTD_API AIntroActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AIntroActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCapsuleComponent* Capsule;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraComponent* NiagaraComponent;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* DialogueDataTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UDialogue> DialogueClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ULoadingScreen> LoadingScreenClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName NewLevel;
	
	UPROPERTY()
	UDialogue* Dialogue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<int32, UMaterialInterface*> StoneMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<int32, UNiagaraSystem*> StoneAuras;
	
	// dialogue starts from the start node
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 StartNode;

	// dialogue starts from the start node
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 EndNode;
	
	// next node can be choices or just a dialogue
	TArray<int32> NextNodes;

	bool bIsNextNodeAvailable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NextNodeCooldown;

	// cannot use since UPROPERTY variables are in the structure
	//FIntroDialogueData Data;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	// for changing opacity of the mesh
	float OpacityProgress;

	// rate for changing opacity
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float OpacityInRate;

	// rate for the timer
	// time for being 1.0 -> (1.0 * TimerInRate / OpacityInRate) 
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimerInRate;
	
	FTimerHandle OpacityTimerHandle;
	FTimerHandle CooldownTimerHandle;
	
	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

public:
	void GraduallyChangeOpacity();
	
	UFUNCTION(BlueprintCallable)
	void AddOpacity();
	
	// MVC M: DataTable V: Diagloue C: IntroActor
	UFUNCTION(BlueprintCallable)
	void StartDialogue();

	bool bIsDialogueStarted;

	// for displaying the next text
	UFUNCTION(BlueprintCallable)
	void SetNextDialogue(int32 ID);
	
	UFUNCTION(BlueprintCallable)
	void HidePlayerUI();

	UFUNCTION()
	void SetNextNodeAvailable();

	void SetDialogueAndUpdateNextNode(int32 ID);

	void SetChoicesBlock(TArray<int32> IDs) const;

	void UpdateNextNodeIDByCurrentID(int32 ID);

	void LoadingAndOpenLevel();

	void CreateDialogueWidget();
};
