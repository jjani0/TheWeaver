// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "DMonsterAIController.generated.h"


class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;
class UAISenseConfig_Team;
class UAISenseConfig_Damage;
/**
 * 
 */
UCLASS()
class PROJECTD_API ADMonsterAIController : public AAIController
{
	GENERATED_BODY()

public:
	ADMonsterAIController(const FObjectInitializer& ObjectInitializer);

	//~ Begin IGenericTeamAgentInterface Interface
	virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const;
	//~ End IGenericTeamAgentInterface Interface

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
protected:
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	UAIPerceptionComponent* DMonsterPerceptionComponent;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	UAISenseConfig_Sight* AISenseConfig_Sight;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	UAISenseConfig_Hearing* AISenseConfig_Hearing;

	// UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	// UAISenseConfig_Team* AISenseConfig_Team;
	//
	// UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	// UAISenseConfig_Damage* AISenseConfig_Damage;

	UFUNCTION()
	virtual void OnEnemyPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

private:
	FGenericTeamId MonsterTeamId;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"))
	UBehaviorTree* DMonsterAIBehaviorTree;
};
