// Fill out your copyright notice in the Description page of Project Settings.

#include "DHitCameraShake.h"
#include "Shakes/WaveOscillatorCameraShakePattern.h"

UDHitCameraShake::UDHitCameraShake(const FObjectInitializer& ObjectInitializer)
	:UCameraShakeBase(ObjectInitializer)
{
	UWaveOscillatorCameraShakePattern* Pattern = CreateDefaultSubobject<UWaveOscillatorCameraShakePattern>(TEXT("HitShakePattern"));
	Pattern->Duration = 0.15f;
	Pattern->BlendInTime = 0.02f;
	Pattern->BlendOutTime = 0.05f;

	// 위치 진동 (Z축)
	FWaveOscillator LocZ;
	LocZ.Amplitude = 3.f;
	LocZ.Frequency = 25.f;
	Pattern->Z = LocZ;

	// 회전 진동 (Pitch, Yaw)
	FWaveOscillator RotPitch;
	RotPitch.Amplitude = 1.5f;
	RotPitch.Frequency = 30.f;
	Pattern->Pitch = RotPitch;

	FWaveOscillator RotYaw;
	RotYaw.Amplitude = 1.f;
	RotYaw.Frequency = 30.f;
	Pattern->Yaw = RotYaw;

	SetRootShakePattern(Pattern);
	
}
