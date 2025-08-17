// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragWidget.generated.h"


class UImage;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDragWidget : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(meta=(BindWidget))
	UImage* DragImage;

public:
	void SetImage(UTexture2D* Image);
};
