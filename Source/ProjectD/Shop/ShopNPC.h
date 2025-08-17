// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable/InteractableActor.h"
#include "ShopNPC.generated.h"


class UShop;
class UCapsuleComponent;
UCLASS()
class PROJECTD_API AShopNPC : public AInteractableActor
{
	GENERATED_BODY()

public:
	AShopNPC();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkeletalMeshComponent* SkeletalMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* ItemDataTable;
	
public:
	void InitShopItemCountMap();
	
	virtual void BeginPlay() override;
	
	virtual void Interact() override;

public:
	UPROPERTY()
	UShop* Shop;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UShop> ShopClass;

	TMap<FName, int32> ShopItemCountMap;
	
	UFUNCTION()
	void SetShopWidgetInVisible(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex);
};