// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "GameplayCueNotify_Static.h"
#include "DGCHitImpact.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGCHitImpact : public UGameplayCueNotify_Static
{
	GENERATED_BODY()

public:
	virtual bool OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HitImpact")
	TObjectPtr<USoundBase> ImpactSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HitImpact")
	TObjectPtr<UNiagaraSystem> ImpactFX;
};
