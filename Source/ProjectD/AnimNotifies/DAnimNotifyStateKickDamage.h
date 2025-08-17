// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameplayEffect.h"
#include "DAnimNotifyStateKickDamage.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDAnimNotifyStateKickDamage : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Kick")
	FName SocketName = "KickSocket_R";
	
	UPROPERTY(EditAnywhere, Category = "Kick")
	FGameplayTag TriggerGameplayTag;

	// 데미지 배율로 사용할 값
	UPROPERTY(EditAnywhere, Category = "Kick")
	float ComboAttackLevel = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trail")
	TObjectPtr<UNiagaraSystem> TrailEffect;

private:
	
	UPROPERTY()
	TObjectPtr<UNiagaraComponent> SpawnedTrailComponent;
};
