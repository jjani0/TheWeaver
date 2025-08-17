// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGASUserWidget.h"
#include "Blueprint/UserWidget.h"
#include "DSkillQuickSlotHUD.generated.h"

class USkillQuickSlot;
class USkillSlot;
class UProgressBar;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDSkillQuickSlotHUD : public UDGASUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;
	
	// QuickSlots
	// A group
	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotA1;

	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotA2;

	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotA3;

	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotA4;

	// B group
	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotB1;

	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotB2;

	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotB3;

	UPROPERTY(meta = (BindWidget))
	USkillQuickSlot* QuickSlotB4;

public:
	// Switch skill slot animation
	UPROPERTY(meta = (BindWidgetAnim), EditAnywhere, BlueprintReadWrite, Transient)
	UWidgetAnimation* SwitchSkillSlotAnim;

	// whether quick slot type A/B is on the front or not
	bool bPlaySwitch;
	

public:
	void SwitchSkillSlot();
	
	void ClickSkillQuickSlot(int32 SlotIndex);

	virtual void SetAbilitySystemComponent(AActor* InOwner) override;
};
