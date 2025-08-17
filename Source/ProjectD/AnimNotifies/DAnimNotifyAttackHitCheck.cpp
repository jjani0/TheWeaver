// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/DAnimNotifyAttackHitCheck.h"
#include "AbilitySystemBlueprintLibrary.h"

UDAnimNotifyAttackHitCheck::UDAnimNotifyAttackHitCheck()
{
	ComboAttackLevel = 1.0f;
}

FString UDAnimNotifyAttackHitCheck::GetNotifyName_Implementation() const
{
	return TEXT("GASAttackHitCheck");
}

void UDAnimNotifyAttackHitCheck::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (MeshComp)
	{
		AActor* OwnerActor = MeshComp->GetOwner();
		if (OwnerActor)
		{
			UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerActor);
			if (ASC)
			{
				FGameplayEventData PayloadData;
				PayloadData.EventMagnitude = ComboAttackLevel;
				UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, TriggerGameplayTag, PayloadData);
			}
#if WITH_EDITOR
			else if (OwnerActor->GetName().Contains(TEXT("Preview")))
			{
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("[Notify] No ASC for %s"), *OwnerActor->GetName());
			}
#endif
		}
	}
}
