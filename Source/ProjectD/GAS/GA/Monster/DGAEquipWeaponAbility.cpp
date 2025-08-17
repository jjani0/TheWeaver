#include "DGAEquipWeaponAbility.h"
#include "ProjectD/DMonster.h"
#include "ProjectD/DWeaponActor.h"
#include "Components/SkeletalMeshComponent.h" // GetMesh()를 위해 추가


UDGAEquipWeaponAbility::UDGAEquipWeaponAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

bool UDGAEquipWeaponAbility::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}
	
	if (!RightHandWeaponClass && !LeftHandWeaponClass)
	{
		return false;
	}

	return true;
}

void UDGAEquipWeaponAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ADMonster* Monster = Cast<ADMonster>(ActorInfo->AvatarActor.Get());
	if (!Monster)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UWorld* World = GetWorld();
	if (World)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = Monster;
		SpawnParams.Instigator = Monster;

		// --- 오른손 무기 스폰 로직 ---
		if (RightHandWeaponClass && !RightHandSocketName.IsNone() && !Monster->CurrentWeaponRight)
		{
			ADWeaponActor* SpawnedWeapon = World->SpawnActor<ADWeaponActor>(RightHandWeaponClass, Monster->GetActorLocation(), Monster->GetActorRotation(), SpawnParams);
			if (SpawnedWeapon)
			{
				SpawnedWeapon->AttachToComponent(Monster->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, RightHandSocketName);
				Monster->CurrentWeaponRight = SpawnedWeapon;
				if (SpawnedWeapon->OnWeaponHitTarget.IsBound())
				{
					SpawnedWeapon->OnWeaponHitTarget.Unbind();
				}
				SpawnedWeapon->OnWeaponHitTarget.BindUObject(Monster, &ADMonster::OnWeaponHit);
			}
		}

		// --- 왼손 무기 스폰 로직 ---
		if (LeftHandWeaponClass && !LeftHandSocketName.IsNone() && !Monster->CurrentWeaponLeft)
		{
			ADWeaponActor* SpawnedWeapon = World->SpawnActor<ADWeaponActor>(LeftHandWeaponClass, Monster->GetActorLocation(), Monster->GetActorRotation(), SpawnParams);
			if (SpawnedWeapon)
			{
				SpawnedWeapon->AttachToComponent(Monster->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, LeftHandSocketName);
				Monster->CurrentWeaponLeft = SpawnedWeapon;
				if (SpawnedWeapon->OnWeaponHitTarget.IsBound())
				{
					SpawnedWeapon->OnWeaponHitTarget.Unbind();
				}
				SpawnedWeapon->OnWeaponHitTarget.BindUObject(Monster, &ADMonster::OnWeaponHit);
			}
		}
	}
	
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}