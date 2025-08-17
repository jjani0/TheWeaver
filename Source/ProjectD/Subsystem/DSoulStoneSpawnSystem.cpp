// Fill out your copyright notice in the Description page of Project Settings.


#include "DSoulStoneSpawnSystem.h"
#include "DLogger.h"
#include "DSoulStone.h"

void UDSoulStoneSpawnSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	
}

UDSoulStoneSpawnSystem::UDSoulStoneSpawnSystem()
{
	
}

bool UDSoulStoneSpawnSystem::ShouldCreateSubsystem(UObject* Outer) const
{
	TArray<UClass*> ChildClasses;
	GetDerivedClasses(GetClass(), ChildClasses, false);

	// 최종 자식 클래스만 생성 하도록
	return ChildClasses.Num() == 0;
}

void UDSoulStoneSpawnSystem::SpawnSoulStone(FGameplayTag ElementTag, const FVector& Location, int Grade)
{
	if (!SoulStoneClass || Grade <= 0)
	{
		DLOG_ERROR(TEXT("SoulStone class is not set or invalid grade."));
		return;
	}

	
	
	UWorld* World = GetWorld();
	if (!World)
	{
		DLOG_ERROR(TEXT("World is invalid"));
		return;
	
	}
	int32 MinAmount = 0;
	int32 MaxAmount = 0;
	
	switch (Grade)
	{
	case 1:
		MinAmount = 1;
		MaxAmount = 3;
		break;
	case 2:
		MinAmount = 3;
		MaxAmount = 7;
		break;
	default:
		MinAmount = 17;
		MaxAmount = 20;
		break;	
	}

	// 실제 스폰 개수 계산
	int32 SpawnCount = FMath::RandRange(MinAmount, MaxAmount);

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (0 < SpawnCount)
	{
		FVector SpawnLocation = Location;
		SpawnLocation.Z += 50.f;

		ADSoulStone* SpawnedStone = World->SpawnActor<ADSoulStone>(SoulStoneClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
		if (SpawnedStone)
		{
			SpawnedStone->ItemID = ElementTag.GetTagName();
			SpawnedStone->Amount = SpawnCount;
			SpawnedStone->ElementType = ElementTag;

			DLOGF(TEXT("ActorLocation: %s SpawnLocation: %s SpawnedStoneLocation: %s"), *Location.ToString(), *SpawnLocation.ToString(), *SpawnedStone->GetActorLocation().ToString());

		}
	}
	
}
