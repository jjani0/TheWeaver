// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DPlayerMovementComponent.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDPlayerMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float MaxWalkSpeedBase = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float BackwardSpeedRate = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float SideSpeedRate = 0.9f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float SprintSpeedRate = 1.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float AttackMoveSpeedRate = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float CrouchSpeedRate = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	float BlockSpeedRate = 0.3f;

	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	// float SprintSpeedBase = 800.0f;
	// 
	// UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Speed")
	// float CrouchSpeed = 150.0f;
	

	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
public:
	UDPlayerMovementComponent();
	void BeginPlay();

	// virtual void BeginPlay() override;
	
	// void SetIsRunning(bool bIsRunning);
	// virtual float GetMaxSpeed() const override;
};
