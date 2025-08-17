// Fill out your copyright notice in the Description page of Project Settings.


#include "DAnimNotifyStateFinalAttackTrail.h"
#include "Player/DPlayer.h"
#include "Player/DPlayerWeaponActor.h"
#include "NiagaraComponent.h"

void UDAnimNotifyStateFinalAttackTrail::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (ADPlayer* Player = Cast<ADPlayer>(MeshComp->GetOwner()))
	{
		if (ADPlayerWeaponActor* Weapon = Player->CurrentWeaponRight)
		{
			if (Weapon->FinalAttackTrailComponent)
			{
				Weapon->FinalAttackTrailComponent->Activate(true);
			}
		}
	}
}

void UDAnimNotifyStateFinalAttackTrail::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (ADPlayer* Player = Cast<ADPlayer>(MeshComp->GetOwner()))
	{
		if (ADPlayerWeaponActor* Weapon = Player->CurrentWeaponRight)
		{
			if (Weapon->FinalAttackTrailComponent && Weapon->FinalAttackTrailComponent->IsActive())
			{
				Weapon->FinalAttackTrailComponent->Deactivate();
			}
		}
	}
}
