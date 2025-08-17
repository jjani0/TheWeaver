// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SkillData.h"
#include "Blueprint/UserWidget.h"
#include "UI/DGASUserWidget.h"
#include "SkillSlot.generated.h"


class UImage;

UENUM(BlueprintType)
enum class ESkillSlotType: uint8
{
	SkillTree,
	Quick,
	None
};

struct FSkillData;
class UButton;


UCLASS()
class PROJECTD_API USkillSlot : public UDGASUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	// Drag and Drop
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;

	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	// Hover
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;

public:
	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UImage* img_Icon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SkillID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* SkillDataTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSkillData SkillData;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESkillSlotType SlotType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESkillType SKillType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 QuickSlotID;

protected:
	
	
public:
	// hover image
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor HoverColor;
	
	// original image

public:
	virtual void SetEmptySlot();
	
	virtual void SetSkillDataNAppearance(USkillSlot* OtherSkillSlot);
	
	virtual void SwitchSkillDataNAppearance(USkillSlot* OtherSkillSlot);

	// tint opacity settings if there is a skill on the slot
	virtual void SetItemTintOpacity();

	// tint opacity settings if the slot is empty
	virtual void SetEmptyTintOpacity();
};