// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "DragNDropOperation.generated.h"

class USkillSlot;
class UItemSlot;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDragNDropOperation : public UDragDropOperation
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UItemSlot* ItemSlot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USkillSlot* SkillSlot;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Texture2D;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Text ;
};
