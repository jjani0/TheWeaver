// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ElementSkillTree.generated.h"

class USkillSlot;
/**
 * 
 */
UCLASS()
class PROJECTD_API UElementSkillTree : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& Geometry, const FKeyEvent& KeyEvent) override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* SKillDataTable;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<USkillSlot*> SkillTreeSlots;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<int32, USkillSlot*> SkillIDSlotMap;
	
	void GetSkillSlotWidgets();
};
