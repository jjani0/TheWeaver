// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GA/DGABodyAttackHitCheck.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/AT/DATAbilityTaskTick.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Physics/DCollision.h"
#include "DTags.h"

UDGABodyAttackHitCheck::UDGABodyAttackHitCheck()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = true;

	FGameplayTagContainer AbilityTag;
	AbilityTag.AddTag(DTAG_ACTION_ATTACKHITCHECK_BODY);
	SetAssetTags(AbilityTag);
}

void UDGABodyAttackHitCheck::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                             const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                             const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (TriggerEventData)
	{
		DamageMultiplier = TriggerEventData->EventMagnitude;
	}

	// 상태 초기화
	HitActors.Empty();
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (OwnerCharacter && OwnerCharacter->GetMesh())
	{
		LastTraceLocation = OwnerCharacter->GetMesh()->GetSocketLocation(SocketToTrace);
	}

	// 매 프레임 TickTrace 함수를 실행할 태스크를 시작합니다.
	UDATAbilityTaskTick* TickTask = UDATAbilityTaskTick::CreateTask(this, TEXT("BodyAttackTraceTick"));
	TickTask->OnTick.AddDynamic(this, &UDGABodyAttackHitCheck::TickTrace);
	TickTask->ReadyForActivation();
}

void UDGABodyAttackHitCheck::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	HitActors.Empty();
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDGABodyAttackHitCheck::TickTrace(float DeltaTime)
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (!OwnerCharacter || !OwnerCharacter->GetMesh())
	{
		return;
	}

	const FVector CurrentTraceLocation = OwnerCharacter->GetMesh()->GetSocketLocation(SocketToTrace);
	
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(OwnerCharacter);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::CCHANNEL_DMONSTER));
	
	TArray<FHitResult> HitResults;

	// 이전 프레임 위치와 현재 위치 사이를 스피어 트레이스로 검사합니다.
	UKismetSystemLibrary::SphereTraceMultiForObjects(
		GetWorld(),
		LastTraceLocation,
		CurrentTraceLocation,
		TraceRadius,
		ObjectTypes,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		HitResults,
		true
	);

	for (const FHitResult& Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && !HitActors.Contains(HitActor))
		{
			HitActors.Add(HitActor);
			ApplyDamageAndEffects(Hit);
		}
	}

	LastTraceLocation = CurrentTraceLocation;
}

void UDGABodyAttackHitCheck::ApplyDamageAndEffects(const FHitResult& HitResult)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitResult.GetActor());
	if (TargetASC && DamageEffect)
	{
		FGameplayEffectContextHandle EffectContext = TargetASC->MakeEffectContext();
		EffectContext.AddSourceObject(GetAvatarActorFromActorInfo());
		FGameplayEffectSpecHandle SpecHandle = TargetASC->MakeOutgoingSpec(DamageEffect, GetAbilityLevel(), EffectContext);

		if (SpecHandle.IsValid())
		{
			// SetByCaller 방식으로 최종 데미지를 전달합니다.
			// DamageEffect 에셋에는 Data.Damage 태그로 SetByCaller가 설정되어 있어야 합니다.
			const float FinalDamage = 10.0f * DamageMultiplier;
			SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, FinalDamage);
			TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}
