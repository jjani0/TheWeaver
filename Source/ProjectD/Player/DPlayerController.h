// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/PlayerController.h"
#include "DPlayerController.generated.h"


class UDSkillQuickSlotHUD;
class UDPlayerSystemWidget;
class UDUIManager;
class ADPlayer;
class UInputAction;
/**
 * 
 */
UCLASS()
class PROJECTD_API ADPlayerController : public APlayerController
{
	GENERATED_BODY()
	
	//~ Begin IGenericTeamAgentInterface Interface
	virtual FGenericTeamId GetGenericTeamId() const;
	//~ End IGenericTeamAgentInterface Interface
	
	FGenericTeamId DPlayerTeamId;

	void InitMainHUD() const;

	// 부드러운 회전을 위함
	float RotatingSpeed = 10.f;
	bool bIsRotating = false;
	FRotator TargetRotation;
	
protected:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	virtual void SetupInputComponent() override;

	virtual void OnPossess(APawn* InPawn) override;
	
public:
	ADPlayerController();
	
	virtual void SetControlRotation(const FRotator& NewRotation) override;
	void SetInterpControlRotation(const FRotator& NewRotation);
	
	UPROPERTY()
	UDUIManager* UIManager;
	
	UPROPERTY()
	ADPlayer* DPlayer;

	UPROPERTY()
	UDPlayerSystemWidget* PlayerSystemWidget;

	UPROPERTY()
	UDSkillQuickSlotHUD* SkillQuickSlotHUD;
	
	// UI related InputActions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> OptionAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> InventoryAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> RadialQuickSlotAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> SkillTreeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> InteractAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> SwitchSkillSlotsAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> QuickSkill1Action;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> QuickSkill2Action;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> QuickSkill3Action;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> QuickSkill4Action;
	
	void ToggleOnOptionUI();
	void ToggleOnInventory();
	void ViewRadialQuickSlot();
	void HideRadialQuickSlot();
	void ToggleOnSkillTree();
	void InteractWithActor();
	void SwitchSkillSlots();
	void UseQuickSkill1();
	void UseQuickSkill2();
	void UseQuickSkill3();
	void UseQuickSkill4();
};
