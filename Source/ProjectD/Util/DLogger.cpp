#include "DLogger.h"
#include "Engine/Engine.h"

void DLogger::DLog(const FString& Message, float Duration, FColor Color)
{
	// 1. 콘솔 로그
	UE_LOG(LogTemp, Log, TEXT("%s"), *Message);

	// 2. 화면 로그 (에디터 및 게임 중)
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, Duration, Color, Message);
	// }
}

void DLogger::DLogWarning(const FString& Message, float Duration, FColor Color)
{
	// 1. 콘솔 로그
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Message);

	// 2. 화면 로그 (에디터 및 게임 중)
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, Duration, Color, Message);
	// }
}


void DLogger::DLogError(const FString& Message, float Duration, FColor Color)
{
	// 1. 콘솔 로그
	UE_LOG(LogTemp, Error, TEXT("%s"), *Message);

	// 2. 화면 로그 (에디터 및 게임 중)
	// if (GEngine)
	// {
	// 	GEngine->AddOnScreenDebugMessage(-1, Duration, Color, Message);
	// }
}

void DLogger::DLogDamage(AActor* Source, const FGameplayTag& AttackElement, AActor* Target,
	const FGameplayTag& TargetElement, float Damage)
{
	if (Source && Target)
	{
		
		// DLOGF(TEXT("[%s] Damage: %f"), Source->GetName(), Damage);
	}

	
	DLOG(TEXT("SourceType: " + AttackElement.ToString()));
	DLOG(TEXT("TargetType: " + TargetElement.ToString()));
	DLOGF(TEXT("Damage: %f"), Damage);
	
}
