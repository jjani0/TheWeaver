#include "DGADieBase.h"
#include "AbilitySystemComponent.h"
#include "ProjectD/AI/DMonsterAIController.h"
#include "BrainComponent.h"
#include "DCharacter.h"
#include "DMonster.h"
#include "DWeaponActor.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Components/SkeletalMeshComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Materials/MaterialInstanceDynamic.h" 

UDGADieBase::UDGADieBase()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
}

void UDGADieBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ADCharacter* DCharacter = Cast<ADCharacter>(GetAvatarActorFromActorInfo());
	if (!DCharacter)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	
	if (AController* Controller = DCharacter->GetController())
	{
		if (AAIController* AIController = Cast<AAIController>(Controller))
		{
			if (UBrainComponent* BrainComp = AIController->GetBrainComponent())
			{
				BrainComp->StopLogic(TEXT("Character Died"));
			}
		}
	}
	
	GetAbilitySystemComponentFromActorInfo()->CancelAbilities(nullptr, nullptr, this);
	
	if (UCharacterMovementComponent* MoveComp = DCharacter->GetCharacterMovement())
	{
		MoveComp->DisableMovement();
		MoveComp->StopMovementImmediately();
	}
	DCharacter->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (DeathMontage)
	{
		UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, DeathMontage);
		if(MontageTask)
		{
			MontageTask->OnCompleted.AddDynamic(this, &UDGADieBase::OnMontageEnded);
			MontageTask->OnBlendOut.AddDynamic(this, &UDGADieBase::OnMontageEnded);
			MontageTask->OnInterrupted.AddDynamic(this, &UDGADieBase::OnMontageEnded);
			MontageTask->OnCancelled.AddDynamic(this, &UDGADieBase::OnMontageEnded);
			MontageTask->ReadyForActivation();
		}
		
		UAbilityTask_WaitDelay* ChangeMaterialTask = UAbilityTask_WaitDelay::WaitDelay(this, ChangeMaterialDelay);
		if(ChangeMaterialTask)
		{
			ChangeMaterialTask->OnFinish.AddDynamic(this, &UDGADieBase::OnChangeMaterialTimerFinished);
			ChangeMaterialTask->ReadyForActivation();
		}
	}
	else
	{
		OnChangeMaterialTimerFinished();
		OnMontageEnded();
	}
}

void UDGADieBase::OnChangeMaterialTimerFinished()
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor)
	{
		return;
	}

	if (ADCharacter* DCharacter = Cast<ADCharacter>(AvatarActor))
	{
		if (USkeletalMeshComponent* MeshComp = DCharacter->GetMesh())
		{
			for (int32 i = 0; i < MeshComp->GetNumMaterials(); ++i)
			{
				UMaterialInstanceDynamic* DynamicMaterial = MeshComp->CreateAndSetMaterialInstanceDynamic(i);

				if (DynamicMaterial)
				{
					DynamicMaterial->SetScalarParameterValue(TEXT("Duration"), DeathEffectDuration);
				}
			}
		}
	}
	
	if (DeathVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), DeathVFX, AvatarActor->GetActorLocation(), AvatarActor->GetActorRotation());
	}
}

void UDGADieBase::OnMontageEnded()
{
	UAbilityTask_WaitDelay* WaitTask = UAbilityTask_WaitDelay::WaitDelay(this, DestroyDelay);
	if (WaitTask)
	{
		WaitTask->OnFinish.AddDynamic(this, &UDGADieBase::OnDelayEnd);
		WaitTask->ReadyForActivation();
	}
}

void UDGADieBase::OnDelayEnd()
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (AvatarActor)
	{
		// 몬스터의 경우 무기 액터도 함께 파괴
		if (ADMonster* Monster = Cast<ADMonster>(AvatarActor))
		{
			if (ADWeaponActor* Weapon = Monster->CurrentWeaponLeft)
			{
				Weapon->Destroy();
			}
			if (ADWeaponActor* Weapon = Monster->CurrentWeaponRight)
			{
				Weapon->Destroy();
			}
		}
		
		AvatarActor->Destroy();
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}