// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "Components/PoseableMeshComponent.h"
#include "DGCPerfectDodge.generated.h"

class ADCharacter;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDGCPerfectDodge : public UGameplayCueNotify_Static
{
	GENERATED_BODY()

	void SpawnGhost(ADCharacter* Character) const;
public:
	virtual bool OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PerfectDodge")
	TObjectPtr<USoundBase> SoundCue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PerfectDodge")
	TObjectPtr<UParticleSystem> PerfectDodgeFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PerfectDodge")
	UMaterialInterface* GhostTrailMaterial;

};
