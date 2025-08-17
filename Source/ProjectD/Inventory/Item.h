// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Interactable/InteractableActor.h"
#include "GameFramework/Actor.h"
#include "ItemData.h"
#include "Item.generated.h"


class UPickUpPopUp;
class UWidgetComponent;
class USphereComponent;

UCLASS()
class PROJECTD_API AItem : public AInteractableActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AItem();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// interactable actor
	virtual void Interact() override;
	
public:
	// make it constant, does not change in the runtime
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	const UDataTable* DataTable;

	// set in the editor
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName RowName;

	UPROPERTY()
	FItemData ItemData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag ItemTag;
	
};
