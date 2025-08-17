// Fill out your copyright notice in the Description page of Project Settings.

#include "DGAVineBind.h"
#include "Engine/OverlapResult.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "DCharacter.h"
#include "DCharacterTags.h"

#include "DPlayerTags.h"
#include "DLogger.h"
#include "DStatusEffectTags.h"
#include "Physics/DCollision.h"


void UDGAVineBind::OnConfirmedMagicCircle(const FVector& Location)
{
	if (!SimpleDamageGE)
	{
		DLOG_ERROR(TEXT("BindGE is Invalid"));
		return;
	}

	// CommitAbility를 호출해줘야 코스트,쿨다운 적용됨
	if (!CommitAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
		return;
	}
	
	// 일단은 마법진 위에 스킬 이펙트 적용.
	ADCharacter* SourceCharacter = Cast<ADCharacter>(GetActorInfo().AvatarActor);
	UAbilitySystemComponent* SourceASC = SourceCharacter->GetAbilitySystemComponent();
	if (SourceASC)
	{
		FGameplayCueParameters CurParams;
		CurParams.Location = Location;
		CurParams.Instigator = SourceCharacter;
		SourceASC->ExecuteGameplayCue(DTAG_GC_SKILL_VINEBIND, CurParams);
	}

	// 범위 내 적 탐색
	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(GetAvatarActorFromActorInfo());

	// DrawDebugSphere(
	// 	GetWorld(),
	// 	Location,           // 중심 위치
	// 	Radius,             // 반지름
	// 	16,                 // 구를 그릴 때의 세그먼트 수 (보통 8~32)
	// 	FColor::Green,      // 색상
	// 	false,              // 영구 표시 여부 (false면 일정 시간 후 사라짐)
	// 	2.0f                // 표시 시간 (초)
	// );
	
	bool bHit = GetWorld()->OverlapMultiByObjectType(
		Overlaps,
		Location,
		FQuat::Identity,
		FCollisionObjectQueryParams(ECollisionChannel::ECC_Pawn),
		FCollisionShape::MakeSphere(Radius),
		Params
	);

	// 2. 탐색된 적에게 상태 효과 적용
	for (const FOverlapResult& Result : Overlaps)
	{
		ADCharacter* Target = Cast<ADCharacter>(Result.GetActor());
		if (!Target || Target == GetAvatarActorFromActorInfo())
			continue;
		
		// 타겟에 BindingWood 이펙트 부여.
		UAbilitySystemComponent* TargetASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Target);
		if (TargetASC)
		{
			FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(SimpleDamageGE, 1.0f);
			if (SpecHandle.IsValid())
			{
				// SimpleDamageGE에 안넣어줘도 되긴함.
				float AttackDamage = Damage.GetValueAtLevel(GetAbilityLevel());
				SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, AttackDamage);
				//  SimpleDamageGE에 Data.Level 안넣어주면 기본 1로 설정됨.
				SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_LEVEL, 1);
				//  SimpleDamageGE에 상태효과 부여
				// Bind도 Wood, Metal, Water? 3개로 나눠줘야함.
				SpecHandle.Data->AddDynamicAssetTag(DTAG_DEBUFF_BIND);
				
				TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
			}
		}
	}
	
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

UDGAVineBind::UDGAVineBind()
{
	InitTag(DTAG_SKILL_VINEBIND);
}

void UDGAVineBind::InputPressed(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputPressed(Handle, ActorInfo, ActivationInfo);

	if (IsActive())
	{
		ConfirmMagicCircle();	
	}
	
}

void UDGAVineBind::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputReleased(Handle, ActorInfo, ActivationInfo);

	if (IsActive())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
	}
}
