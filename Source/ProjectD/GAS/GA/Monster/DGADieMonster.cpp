// Fill out your copyright notice in the Description page of Project Settings.


#include "DGADieMonster.h"
#include "DMonster.h"
#include "Subsystem/DSoulStoneSpawnSystem.h"

UDGADieMonster::UDGADieMonster()
{
	Grade = 1;
	ElementType = FGameplayTag::EmptyTag;
}

void UDGADieMonster::OnDelayEnd()
{
	ADMonster* Monster = Cast<ADMonster>(GetAvatarActorFromActorInfo());
	UWorld* World = GetWorld();

	// 부모 클래스의 OnDelayEnd를 호출하여 액터 소멸 로직을 실행합니다.
	Super::OnDelayEnd();
	
	if (World)
	{
		if (UDSoulStoneSpawnSystem* SoulStoneSpawnSystem = World->GetGameInstance()->GetSubsystem<UDSoulStoneSpawnSystem>())
		{
			SoulStoneSpawnSystem->SpawnSoulStone(ElementType, Monster->GetActorLocation(), Grade);
		}
	}
}