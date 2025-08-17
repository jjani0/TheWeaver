// Fill out your copyright notice in the Description page of Project Settings.


#include "DGCPerfectDodge.h"
#include "Kismet/GameplayStatics.h"
#include "DCharacter.h"
#include "Sound/SoundCue.h"
#include "DLogger.h"
#include "Components/PoseableMeshComponent.h"

void UDGCPerfectDodge::SpawnGhost(ADCharacter* Character) const
{
	if (!Character || !Character->GetMesh()) return;

	Character->SpawnGhost();

}

bool UDGCPerfectDodge::OnExecute_Implementation(AActor* MyTarget,
                                                const FGameplayCueParameters& Parameters) const
{
	DLOG(TEXT("PerfectDodgeFX activated"));

	const FHitResult* HitResult = Parameters.EffectContext.GetHitResult();
	if (HitResult)
	{
		// 참고용 코드 일뿐
	}
	
	ADCharacter* Character = Cast<ADCharacter>(MyTarget);
	if (Character)
	{
		if (GhostTrailMaterial)
		{
			SpawnGhost(Character);
		}
		
		if (!SoundCue)
		{
			DLOG_ERROR(TEXT("UGC_State_Invincible_PerfectDodge::OnExecute_Implementation: Sound is nullptr"));
			return false;
		}
		UGameplayStatics::PlaySoundAtLocation(
			this,                      // 보통 Actor 또는 UObject
			SoundCue,                 // USoundBase* 또는 USoundCue*
			Character->GetActorLocation()        // 재생 위치
		);

		if (!PerfectDodgeFX)
		{
			DLOG_ERROR(TEXT("UGC_State_Invincible_PerfectDodge::OnExecute_Implementation: PerfectDodgeFX is nullptr"));
			return false;
		}

		// 1. 회피 시작 위치 저장
		FVector SpawnLocation = Character->GetActorLocation();
		FRotator SpawnRotation = Character->GetActorRotation(); // 필요시

		// 2. 해당 위치에 파티클 생성
		UGameplayStatics::SpawnEmitterAtLocation(
			Character->GetWorld(),
			PerfectDodgeFX,     // UParticleSystem* or UNiagaraSystem*
			SpawnLocation,
			SpawnRotation
		);
		
	}
	
	return Super::OnExecute_Implementation(MyTarget, Parameters);

}
