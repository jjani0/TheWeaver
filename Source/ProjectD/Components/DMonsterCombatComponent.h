// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProjectD/Interfaces/DCombatInterface.h"
#include "DMonsterCombatComponent.generated.h"

class ADWeaponActor;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTD_API UDMonsterCombatComponent : public UActorComponent, public IDCombatInterface
{
	GENERATED_BODY()

	
public:
	UDMonsterCombatComponent();

protected:
	virtual void BeginPlay() override;
	
};
