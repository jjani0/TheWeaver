
#include "DMonsterCombatComponent.h"
#include "ProjectD/DMonster.h"
#include "ProjectD/DWeaponActor.h"

UDMonsterCombatComponent::UDMonsterCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDMonsterCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
}


