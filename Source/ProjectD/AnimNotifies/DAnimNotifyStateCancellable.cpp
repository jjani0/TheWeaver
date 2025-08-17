// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/DAnimNotifyStateCancellable.h"
#include "DPlayer.h"

void UDAnimNotifyStateCancellable::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	// 노티파이가 시작되면, 캐릭터의 상태를 '전환 가능'으로 설정
	if (ADPlayer* Player = Cast<ADPlayer>(MeshComp->GetOwner()))
	{
		Player->SetCanTransitionOutOfMontage(true);
	}
}

void UDAnimNotifyStateCancellable::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	// 노티파이가 끝나면, 캐릭터의 상태를 '전환 불가능'으로
	if (ADPlayer* Player = Cast<ADPlayer>(MeshComp->GetOwner()))
	{
		Player->SetCanTransitionOutOfMontage(false);
	}
}