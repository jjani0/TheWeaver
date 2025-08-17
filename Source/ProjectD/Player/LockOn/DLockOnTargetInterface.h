// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DLockOnTargetInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UDLockOnTargetInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class PROJECTD_API IDLockOnTargetInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	// 타겟팅 가능한 상태인지 판별
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "LockOn")
	bool CanBeTargeted() const;
	
};
