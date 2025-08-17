#include "GAS/GA/DGAAttackHitCheck.h"
#include "ProjectD.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/AT/DATAbilityTaskTick.h"
#include "DPlayer.h"
#include "Physics/DCollision.h"
#include "DCharacter.h"
#include "Util/ProjectDFunctionLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Slate/SGameLayerManager.h"

UDGAAttackHitCheck::UDGAAttackHitCheck()
{
	// 어빌리티 인스턴스를 액터별로 생성하도록 설정
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	// 인스턴스화된 어빌리티가 재실행될 수 있도록 설정
	bRetriggerInstancedAbility = true;
}

void UDGAAttackHitCheck::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (TriggerEventData)
	{
		DamageMultiplier = TriggerEventData->EventMagnitude;
	}
	
	// 어빌리티 활성화 시 데이터 초기화
	TraceStartHistory.Empty();
	TraceMidHistory.Empty();
	TraceEndHistory.Empty();
	HitActors.Empty();

	// 매 프레임 판정을 위한 Tick 태스크 시작
	UDATAbilityTaskTick* TickTask = UDATAbilityTaskTick::CreateTask(this, TEXT("AttackTraceTickTask"));
	TickTask->OnTick.AddDynamic(this, &UDGAAttackHitCheck::AttackTraceTick);
	TickTask->ReadyForActivation();
}

void UDGAAttackHitCheck::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	// 어빌리티 종료 시 데이터 정리
	TraceStartHistory.Empty();
	TraceMidHistory.Empty();
	TraceEndHistory.Empty();
	HitActors.Empty();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDGAAttackHitCheck::AttackTraceTick(float DeltaTime)
{
	ADPlayer* Player = Cast<ADPlayer>(GetAvatarActorFromActorInfo());
	if (!Player || !Player->CurrentWeaponRight || !Player->CurrentWeaponRight->WeaponMesh) return;

	UStaticMeshComponent* WeaponMesh = Player->CurrentWeaponRight->WeaponMesh;

	const FVector CurrStart = WeaponMesh->GetSocketLocation("TraceStart");
	const FVector CurrMid = WeaponMesh->GetSocketLocation("TraceMid");
	const FVector CurrEnd = WeaponMesh->GetSocketLocation("TraceEnd");
	const FVector CurrThrust = WeaponMesh->GetSocketLocation("TraceEnd");
	
	// 이전 프레임 정보가 있을 때만 트레이스 실행
	if (TraceStartHistory.Num() > 0)
	{
		const FVector PrevStart = TraceStartHistory.Last();
		const FVector PrevMid = TraceMidHistory.Last();
		const FVector PrevEnd = TraceEndHistory.Last();
		const FVector PrevThrust = TraceThrustHistory.Last();

		// 모든 충돌 결과를 누적
		TArray<FHitResult> AllHitResults;
		
		// 각 트레이스의 임시 결과
		TArray<FHitResult> TempHitResults;
        
		TArray<AActor*> ActorsToIgnore;
		ActorsToIgnore.Add(GetAvatarActorFromActorInfo());

		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::CCHANNEL_DMONSTER));

		// 각 소켓의 이동 경로를 추적하고 결과를 AllHitResults에 추가
		UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(), PrevStart, CurrStart, 15.0f, ObjectTypes, false, ActorsToIgnore, EDrawDebugTrace::None, TempHitResults, true);
		AllHitResults.Append(TempHitResults);

		UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(), PrevMid, CurrMid, 15.0f, ObjectTypes, false, ActorsToIgnore, EDrawDebugTrace::None, TempHitResults, true);
		AllHitResults.Append(TempHitResults);

		UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(), PrevEnd, CurrEnd, 15.0f, ObjectTypes, false, ActorsToIgnore, EDrawDebugTrace::None, TempHitResults, true);
		AllHitResults.Append(TempHitResults);

		// 터널링 방지를 위한 추가 추적 및 결과 추가
		UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(), CurrStart, CurrEnd, 15.0f, ObjectTypes, false, ActorsToIgnore, EDrawDebugTrace::None, TempHitResults, true);
		AllHitResults.Append(TempHitResults);

		// 찌르기 보강
		// UKismetSystemLibrary::SphereTraceMultiForObjects(GetWorld(), PrevThrust, CurrThrust, 30.0f, ObjectTypes, false, ActorsToIgnore, EDrawDebugTrace::None, TempHitResults, true);
		// AllHitResults.Append(TempHitResults);
		
		// 최종 충돌 여부 판단
		const bool bDidHit = AllHitResults.Num() > 0;
		
		// const FColor DebugColor = bDidHit ? FColor::Green : FColor::Blue;
		//
		// DrawDebugLine(GetWorld(), PrevStart, CurrStart, DebugColor, false, 2.f, 0, 1.5f);
		// DrawDebugLine(GetWorld(), PrevMid, CurrMid, DebugColor, false, 2.f, 0, 1.5f);
		// DrawDebugLine(GetWorld(), PrevEnd, CurrEnd, DebugColor, false, 2.f, 0, 1.5f);
		// DrawDebugLine(GetWorld(), CurrStart, CurrEnd, DebugColor, false, 2.f, 0, 1.0f);
		//
		// const float PointSize = 10.0f;
		// DrawDebugPoint(GetWorld(), CurrStart, PointSize, FColor::Red, false, 2.f);
		// DrawDebugPoint(GetWorld(), CurrMid, PointSize, FColor::Red, false, 2.f);
		// DrawDebugPoint(GetWorld(), CurrEnd, PointSize, FColor::Red, false, 2.f);

		for (const FHitResult& Hit : AllHitResults)
		{
			// 중복 피격 방지
			if (Hit.GetActor() && !HitActors.Contains(Hit.GetActor()))
			{
				HitActors.Add(Hit.GetActor());
				ApplyDamageAndEffects(Hit);
			}
		}
	}

	// 현재 위치를 히스토리에 저장
	TraceStartHistory.Add(CurrStart);
	TraceMidHistory.Add(CurrMid);
	TraceEndHistory.Add(CurrEnd);
	TraceThrustHistory.Add(CurrThrust);
}

void UDGAAttackHitCheck::ApplyDamageAndEffects(const FHitResult& HitResult)
{
	ADCharacter* Target = Cast<ADCharacter>(HitResult.GetActor());
	if (Target && IsValid(DamageEffect))
	{
		const FVector ImpactPoint = HitResult.ImpactPoint;
		const FName BoneName = HitResult.BoneName;
		const FString ComponentName = HitResult.GetComponent() ? HitResult.GetComponent()->GetName() : TEXT("None");

		// 뼈 이름
		// UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s, Component: %s, Bone: %s"),
		// 	*Target->GetName(), *ComponentName, *BoneName.ToString());

		// 피격 지점 확인 (파란 구)
		// DrawDebugSphere(GetWorld(), ImpactPoint, 10.f, 12, FColor::Red, false, 2.f);

		if (UAbilitySystemComponent* TargetASC = Target->GetAbilitySystemComponent())
		{
			FGameplayCueParameters CueParam;
			CueParam.Location = ImpactPoint;

			TargetASC->ExecuteGameplayCue(DTAG_GC_HIT_IMPACT, CueParam);
		}
		
		ADPlayer* Player = Cast<ADPlayer>(CurrentActorInfo->AvatarActor);
		if (Player)
		{
			UProjectDFunctionLibrary::PlayHitCameraShake(Player,0.1f,0.1f);
		}
		
		
		// 데미지 GameplayEffect 적용
		FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect, 1.0f);
		if (SpecHandle.IsValid())
		{
			const float FinalDamage = Damage * DamageMultiplier;
			SpecHandle.Data->SetSetByCallerMagnitude(DTAG_DATA_DAMAGE, FinalDamage);
			Target->GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*(SpecHandle.Data.Get()));
		}
	}
}