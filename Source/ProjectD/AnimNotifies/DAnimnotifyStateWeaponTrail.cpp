// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/DAnimnotifyStateWeaponTrail.h"
#include "Player/DPlayer.h"
#include "Player/DPlayerWeaponActor.h"
#include "NiagaraComponent.h"

void UDAnimnotifyStateWeaponTrail::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (ADPlayer* Player = Cast<ADPlayer>(MeshComp->GetOwner()))
	{
		if (ADPlayerWeaponActor* Weapon = Player->CurrentWeaponRight) // 현재 장착된 무기 확인
		{
			if (UNiagaraComponent* TrailComponent = Weapon->SwingTrailComponent)
			{
				TrailComponent->Activate(true); // 스윙 트레일 활성화
			}
		}
	}
}

void UDAnimnotifyStateWeaponTrail::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (ADPlayer* Player = Cast<ADPlayer>(MeshComp->GetOwner()))
	{
		if (ADPlayerWeaponActor* Weapon = Player->CurrentWeaponRight)
		{
			if (UNiagaraComponent* TrailComponent = Weapon->SwingTrailComponent)
			{
				TrailComponent->Deactivate(); // 스윙 트레일 비활성화
			}
		}
	}
}
