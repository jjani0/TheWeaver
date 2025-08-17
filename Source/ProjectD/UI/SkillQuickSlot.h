// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SkillTree/SkillSlot.h"
#include "SkillQuickSlot.generated.h"

class UProgressBar;
/**
 * 
 */
UCLASS()
class PROJECTD_API USkillQuickSlot : public USkillSlot
{
	GENERATED_BODY()

	// Drag and Drop
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	// Hover
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

public:
	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UProgressBar* CooldownBar;

	// cool time timer
	UPROPERTY()
	FTimerHandle TimerHandle;

	// time for accumulating progress bar
	float RemainingTime = 0.0f;
	// cool time per skill
	float CoolTime = 0.0f;
	
	void StartCoolTime();
	
	void UpdateCoolTime();

public:
	// hover image

	// original image

public:
	UFUNCTION(BlueprintCallable)
	void UseSkill();

	UFUNCTION()
	void OnCooldownStart(FGameplayTag CooldownTag);
	
	virtual void SetAbilitySystemComponent(AActor* InOwner) override;
};
