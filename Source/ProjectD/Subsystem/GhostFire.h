// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GhostFire.generated.h"

UCLASS()
class PROJECTD_API AGhostFire : public AActor
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GhostFire")
	class UNiagaraComponent* GhostFireEffect;

	UPROPERTY()
	USceneComponent* ShakeTarget; 

private:
	FVector GetShakeOffset() const;

public:	
	// Sets default values for this actor's properties
	AGhostFire();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere)
	float ShakeIntensity;

	UPROPERTY(EditAnywhere)
	bool bEnableShake;

private:
	float TimeOffset;
	float ElapsedTime;
	
};
