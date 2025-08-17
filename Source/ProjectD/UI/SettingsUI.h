// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingsUI.generated.h"

class USlider;
class UOptionBlock;
/**
 * 
 */
UCLASS()
class PROJECTD_API USettingsUI : public UUserWidget
{
	GENERATED_BODY()


	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))
	USlider* VolumeSlider;

	
};
