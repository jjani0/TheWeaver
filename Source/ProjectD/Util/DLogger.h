#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

class DLogger
{
public:
    // 기본 로그 함수
    static void DLog(const FString& Message, float Duration = 3.f, FColor Color = FColor::Emerald);
    static void DLogWarning(const FString& Message, float Duration = 3.f, FColor Color = FColor::Yellow);
    static void DLogError(const FString& Message, float Duration = 3.f, FColor Color = FColor::Red);

    static void DLogDamage(AActor* Source, const FGameplayTag& AttackElement,
							AActor* Target, const FGameplayTag& TargetElement, float Damage);
};

// 매크로 정의
#define DLOG(Message) DLogger::DLog(Message)
#define DLOG_WARNING(Message) DLogger::DLogWarning(Message)
#define DLOG_ERROR(Message) DLogger::DLogError(Message)

#define DLOGF(Format, ...) DLogger::DLog(FString::Printf(Format, ##__VA_ARGS__))
#define DLOGF_WARNING(Format, ...) DLogger::DLogWarning(FString::Printf(Format, ##__VA_ARGS__))
#define DLOGF_ERROR(Format, ...) DLogger::DLogError(FString::Printf(Format, ##__VA_ARGS__))
