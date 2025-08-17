// // Fill out your copyright notice in the Description page of Project Settings.
//
// #include "GAS/GA/DGAEquipPlayerWeaponAbility.h"
// #include "Player/DPlayer.h"
// #include "Player/DPlayerWeaponActor.h"
// #include "Components/SkeletalMeshComponent.h"
//
//
// UDGAEquipPlayerWeaponAbility::UDGAEquipPlayerWeaponAbility()
// {
// 	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
// 	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
// }
//
// bool UDGAEquipPlayerWeaponAbility::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
// 	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
// 	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
// {
// 	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
// 	{
// 		return false;
// 	}
// 	
// 	if (!RightHandWeaponClass && !LeftHandWeaponClass)
// 	{
// 		return false;
// 	}
//
// 	return true;
// }
//
// void UDGAEquipPlayerWeaponAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
// 	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
// 	const FGameplayEventData* TriggerEventData)
// {
// 	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
// 	
//
// 	ADPlayer* Player = Cast<ADPlayer>(ActorInfo->AvatarActor.Get());
// 	if (!Player)
// 	{
// 		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
// 		return;
// 	}
//
// 	UWorld* World = GetWorld();
// 	if (World)
// 	{
// 		FActorSpawnParameters SpawnParams;
// 		SpawnParams.Owner = Player;
// 		SpawnParams.Instigator = Player;
//
// 		// 오른손 무기
// 		if (RightHandWeaponClass && !RightHandSocketName.IsNone())
// 		{
// 			// 기존 무기 삭제(필요하면)
// 			if (Player->CurrentWeaponRight)
// 			{
// 				Player->CurrentWeaponRight->Destroy();
// 				Player->CurrentWeaponRight = nullptr;
// 			}
//
// 			ADPlayerWeaponActor* SpawnedWeapon = World->SpawnActor<ADPlayerWeaponActor>(RightHandWeaponClass, Player->GetActorLocation(), Player->GetActorRotation(), SpawnParams);
// 			if (SpawnedWeapon)
// 			{
// 				SpawnedWeapon->AttachToComponent(Player->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, RightHandSocketName);
// 				Player->CurrentWeaponRight = SpawnedWeapon;
// 				SpawnedWeapon->OnWeaponHitTarget.BindUObject(Player, &ADPlayer::OnWeaponHit);
// 			}
// 		}
//
// 		// 왼손 무기도 위와 동일하게 추가 가능
// 		// (LeftHandWeaponClass, LeftHandSocketName, Player->CurrentWeaponLeft 등으로 처리)
// 	}
//
// 	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
// }
