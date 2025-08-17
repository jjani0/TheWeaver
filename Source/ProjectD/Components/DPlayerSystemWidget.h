// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/ItemData.h"
#include "SkillTree/SkillData.h"
#include "DPlayerSystemWidget.generated.h"


class UDUIManager;
class UOptionUI;
class UElementSkillTree;
class UDSkillQuickSlotHUD;
class URadialQuickSlot;
class UInventory;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTD_API UDPlayerSystemWidget : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDPlayerSystemWidget();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void Initialize() const;
	
	void SetVisible(bool Visible);
	
public:
	UPROPERTY()
	UDUIManager* UIManager;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* ItemDataTable;
	
	// widgets
	UPROPERTY()
	UInventory* Inventory;
	
	UPROPERTY()
	URadialQuickSlot* RadialQuickSlot;
	
	UPROPERTY()
	UElementSkillTree* SkillTree;

	// widget class
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UInventory> InventoryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<URadialQuickSlot> RadialQuickSlotClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UElementSkillTree> ElementSkillTreeClass;

	// player inventory items // mutable
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FName, int32> PlayerItemCountMap;

	// items in radial quick slot
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<int32, FItemData> RadialQuickSlotItemDataMap;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<int32, FSkillData> SkillQuickSlotMap;

// ItemCountMap related functions
public:
	void InitItemCountMap();

	void UpdateItemCountMap(FName Name, int32 Count);

	void RemoveFromItemCountMap(FName Name);
	
	int32 GetItemCount(FName Name);

// viewport visibility related functions
public:
	void ToggleInventoryToViewport();
	void ToggleOnInventoryToViewport();
	
	void ToggleRadialQuickSlotViewport();
	void AddRadialQuickSlotToViewport();
	void ExitRadialQuickSlotViewport();

	void ToggleSkillTreeToViewport();
	void ToggleOnSkillTreeToViewport();

	void InteractWithActor();
};
