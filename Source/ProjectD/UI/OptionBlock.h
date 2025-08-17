// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OptionBlock.generated.h"

class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class PROJECTD_API UOptionBlock : public UUserWidget
{
	GENERATED_BODY()

	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UButton* Button;
	
	UPROPERTY(meta = (BindWidget), BlueprintReadWrite)
	UTextBlock* TextBlock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Text;
};
