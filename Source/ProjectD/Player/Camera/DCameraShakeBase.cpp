// Fill out your copyright notice in the Description page of Project Settings.


#include "DCameraShakeBase.h"
#include "Shakes/WaveOscillatorCameraShakePattern.h"

float UDCameraShakeBase::Power = 10;
UDCameraShakeBase::UDCameraShakeBase(const FObjectInitializer& ObjectInitializer)
	:UCameraShakeBase(ObjectInitializer)
{
	UWaveOscillatorCameraShakePattern* Pattern = CreateDefaultSubobject<UWaveOscillatorCameraShakePattern>(TEXT("HitShakePattern"));
	Pattern->Duration = 0.15f;
	Pattern->BlendInTime = 0.02f;
	Pattern->BlendOutTime = 0.05f;

	// 위치 진동 (Z축)
	FWaveOscillator LocZ;
	LocZ.Amplitude = 3.f * Power;
	LocZ.Frequency = 25.f * Power;
	Pattern->Z = LocZ;

	// 회전 진동 (Pitch, Yaw)
	FWaveOscillator RotPitch;
	RotPitch.Amplitude = 1.5f * Power;
	RotPitch.Frequency = 30.f * Power;
	Pattern->Pitch = RotPitch;

	FWaveOscillator RotYaw;
	RotYaw.Amplitude = 1.f * Power;
	RotYaw.Frequency = 30.f * Power;
	Pattern->Yaw = RotYaw;

	SetRootShakePattern(Pattern);
	
}
