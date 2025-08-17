// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/GC/DGCHitImpact.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Sound/SoundCue.h"

bool UDGCHitImpact::OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const
{
	const FVector SpawnLocation = Parameters.Location;
	const FVector DesiredScale = FVector(2.5f);
	
	if (ImpactFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			MyTarget,
			ImpactFX,       // UNiagaraSystem 타입 변수
			SpawnLocation,
			FRotator::ZeroRotator,
			DesiredScale
		);
	}

	if (ImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			MyTarget,
			ImpactSound,
			SpawnLocation
		);
	}
	


	
	return Super::OnExecute_Implementation(MyTarget, Parameters);

}
