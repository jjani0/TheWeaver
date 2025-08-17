// Fill out your copyright notice in the Description page of Project Settings.


#include "DATInstallMagicCircle.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Kismet/GameplayStatics.h"
#include "DTags.h"
#include "Components/DecalComponent.h"
#include "DPlayerTags.h"

void UDATInstallMagicCircle::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);

	// 카메라가 보고 있는 포인트가 캐릭터보다 가깝다면 최소거리로. 멀다면 최대거리로 마법진을 그리게 하는 기능.
	RenderMaginCircle(DeltaTime);
}

void UDATInstallMagicCircle::Activate()
{
	Super::Activate();

	if (!DecalMaterial)
	{
		EndTask();
		return;
	}

	AActor* Avatar = GetAvatarActor();
	PC = Cast<APlayerController>(Avatar->GetInstigatorController());
	if (!PC) return;

	CurDecalLocation = Avatar->GetActorLocation();
	// 일단 그리기.
	DecalMaginCircle = UGameplayStatics::SpawnDecalAtLocation(
			GetWorld(),
			DecalMaterial,
			FVector(Radius),
			CurDecalLocation,
			FRotator(-90, 0, 0),
			0.f
		);

	bTickingTask = true;
}

void UDATInstallMagicCircle::OnDestroy(bool bInOwnerFinished)
{
	bTickingTask = false;
	if (DecalMaginCircle)
	{
		DecalMaginCircle->DestroyComponent();
		DecalMaginCircle = nullptr;
	}
	
	Super::OnDestroy(bInOwnerFinished);
}
void UDATInstallMagicCircle::RenderMaginCircle(float DeltaTime)
{
	if (!DecalMaginCircle) return;

	FVector PreLocation = DecalMaginCircle->GetComponentLocation();
	FVector NewLocation = PreLocation;

	FVector CamLoc;
	FRotator CamRot;
	PC->GetPlayerViewPoint(CamLoc, CamRot);

	// 라인 트레이스로 지면 찾기
	FVector Start = CamLoc;
	FVector End = Start + CamRot.Vector() * MaxDistance;
	
	FHitResult LookHit;
	AActor* Pawn = PC->GetPawn();

	FCollisionQueryParams Params(SCENE_QUERY_STAT(MagicTrace), true);
	Params.AddIgnoredActor(Pawn);

	if (GetWorld()->LineTraceSingleByChannel(LookHit, Start, End, ECC_Visibility, Params))
	{
		NewLocation = LookHit.Location;
	}
	else
	{
		//저멀리 지평선을 바라볼때는 최대거리에 그리는거?
		FVector VerticalStart = End;
		FVector VerticalEnd = VerticalStart - FVector(0, 0, 10000.f);

		FHitResult GroundHit;
		if (GetWorld()->LineTraceSingleByChannel(GroundHit,VerticalStart,VerticalEnd,ECC_Visibility,Params))
		{
			// FRotator Rot = GroundHit.Normal.Rotation();
			// Rot.Pitch -= 90.f;
			//GroundHit.Location.Z += 10.f;
			
			NewLocation = GroundHit.Location;
		}
	}

	// NewLocation과 PreLocation 위치 보간
	
	CurDecalLocation = FMath::VInterpTo(PreLocation, NewLocation, DeltaTime, 10);
	
	DecalMaginCircle->SetWorldLocation(CurDecalLocation);
}

UDATInstallMagicCircle::UDATInstallMagicCircle()
	:DecalMaterial(nullptr), DecalMaginCircle(nullptr), PC(nullptr), Radius(100), MinDistance(100.f), MaxDistance(300.f)
{
	// bTickingTask = true;
}

UDATInstallMagicCircle* UDATInstallMagicCircle::CreateATInstallMagicCircle(UGameplayAbility* OwningAbility,
	FName TaskInstanceName, UMaterialInterface* DecalMagicCircle, float InRadius, float InMaxDistance)
{
	UDATInstallMagicCircle* Task = NewAbilityTask<UDATInstallMagicCircle>(OwningAbility, TaskInstanceName);
	Task->DecalMaterial = DecalMagicCircle;
	Task->Radius = InRadius;
	Task->MaxDistance = FMath::Max(Task->MaxDistance, InMaxDistance);

	return Task;
}

FVector UDATInstallMagicCircle::ConfirmMaginCircle()
{
	EndTask();
	return CurDecalLocation;
}


void UDATInstallMagicCircle::CancelMagicCircle()
{
	EndTask();
}
