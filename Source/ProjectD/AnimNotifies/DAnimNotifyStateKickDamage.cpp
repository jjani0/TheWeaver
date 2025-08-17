// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/DAnimNotifyStateKickDamage.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Physics/DCollision.h"
#include "DTags.h"

void UDAnimNotifyStateKickDamage::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	AActor* OwnerActor = MeshComp->GetOwner();
	if (OwnerActor)
	{
		UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerActor);
		if (ASC)
		{
			// 어빌리티에 ComboAttackLevel 값을 전달하며 실행 이벤트를 보냅니다.
			FGameplayEventData PayloadData;
			PayloadData.EventMagnitude = ComboAttackLevel;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, TriggerGameplayTag, PayloadData);
		}

		if (TrailEffect)
		{
			SpawnedTrailComponent = NewObject<UNiagaraComponent>(MeshComp);
			if (SpawnedTrailComponent)
			{
				SpawnedTrailComponent->SetAsset(TrailEffect);
				SpawnedTrailComponent->RegisterComponentWithWorld(MeshComp->GetWorld());
				SpawnedTrailComponent->AttachToComponent(MeshComp, FAttachmentTransformRules::KeepRelativeTransform, SocketName);
			}
		}
	}
}

void UDAnimNotifyStateKickDamage::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                            const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	
	AActor* OwnerActor = MeshComp->GetOwner();
	if (OwnerActor)
	{
		UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerActor);
		if (ASC)
		{
			// 발차기 판정 어빌리티를 종료시킵니다.
			FGameplayTagContainer TagsToCancel;
			// DGA_BodyAttackHitCheck에 부여한 어빌리티 태그를 넣어줍니다.
			TagsToCancel.AddTag(DTAG_ACTION_ATTACKHITCHECK_BODY); 
			ASC->CancelAbilities(&TagsToCancel);
		}

		if (SpawnedTrailComponent)
		{
			SpawnedTrailComponent->Deactivate();
			SpawnedTrailComponent->DestroyComponent();
			SpawnedTrailComponent = nullptr;
		}
	}

}
