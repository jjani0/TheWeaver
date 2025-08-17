// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DCutSceneEvent.generated.h"
/**
 * 
 */
UINTERFACE(BlueprintType)
class PROJECTD_API UDCutSceneEvent : public UInterface
{
	GENERATED_BODY()
};

class PROJECTD_API IDCutSceneEvent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void OnCutsceneEventTriggered();
};
