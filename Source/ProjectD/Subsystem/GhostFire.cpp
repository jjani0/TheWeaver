// Fill out your copyright notice in the Description page of Project Settings.


#include "GhostFire.h"
#include "NiagaraComponent.h"
//#include "NiagaraFunctionLibrary.h"
#include "Components/SceneComponent.h"
#include "Math/UnrealMathUtility.h"

FVector AGhostFire::GetShakeOffset() const
{
	float OffsetX = FMath::Sin((ElapsedTime + TimeOffset) * 1.3f) * 3.f;
	float OffsetY = FMath::Cos((ElapsedTime + TimeOffset) * 1.5f) * 3.f;
	float OffsetZ = FMath::Sin((ElapsedTime + TimeOffset) * 0.9f) * 1.5f;

	return FVector(OffsetX, OffsetY, OffsetZ);
}

// Sets default values
AGhostFire::AGhostFire()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// 흔들릴 대상 컴포넌트 (ShakeTarget)
	ShakeTarget = CreateDefaultSubobject<USceneComponent>(TEXT("ShakeTarget"));
	ShakeTarget->SetupAttachment(RootComponent);

	// FX 붙이기
	GhostFireEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("GhostFireEffect"));
	GhostFireEffect->SetupAttachment(ShakeTarget);

	ElapsedTime = 0.0f;
	TimeOffset = FMath::FRandRange(0.f, 100.f);

	ShakeIntensity = 1.f;
	bEnableShake = true;

}

// Called when the game starts or when spawned
void AGhostFire::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AGhostFire::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedTime += DeltaTime;
	
	//  2. 흔들림 오프셋 계산
	FVector ShakeOffset = GetShakeOffset();

	// 3. 최종 위치 반영
	if (bEnableShake)
	{
		ShakeTarget->SetRelativeLocation(GetShakeOffset() * ShakeIntensity);
	}
	

}

