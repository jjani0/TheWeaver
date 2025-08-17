// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/DAnimNotifyUnEquipWeapon.h"
#include "ProjectD/Interfaces/DCombatInterface.h"
#include "Player/DPlayer.h"

void UDAnimNotifyUnEquipWeapon::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	AActor* OwnerActor = MeshComp->GetOwner();
	if (!OwnerActor) return;

	if (IDCombatInterface* CombatInterface = Cast<IDCombatInterface>(OwnerActor))
	{
		CombatInterface->Execute_OnWeaponUnEquipped(OwnerActor);
	}
}
