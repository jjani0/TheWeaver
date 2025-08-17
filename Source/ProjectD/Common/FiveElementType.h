#pragma once

#include "CoreMinimal.h"
#include "DTags.h"
#include "FiveElementType.generated.h"

/**
 * EElementType
 * 게임 내 속성 타입 정의 (예: 화, 수, 목, 금, 토)
 *
 */
UENUM(BlueprintType)
enum class EFiveElementType : uint8
{
    // 무속성 또는 기본값
    None     UMETA(DisplayName = "None"),    
    // 화
    Fire     UMETA(DisplayName = "Fire"),   
    // 수
    Water    UMETA(DisplayName = "Water"),   
    // 목
    Wood     UMETA(DisplayName = "Wood"),    
    // 금
    Metal    UMETA(DisplayName = "Metal"), 
    // 토
    Earth    UMETA(DisplayName = "Earth"),   

    // 향후 확장을 위한 예시
    // Light    UMETA(DisplayName = "Light"),
    // Dark     UMETA(DisplayName = "Dark"),
};

static FGameplayTag GetTag(EFiveElementType Type)
{
    const UEnum* EnumPtr = StaticEnum<EFiveElementType>();
    
    if (EnumPtr)
    {
        FString FullName = EnumPtr->GetNameStringByValue((int64)Type);  // "EElementType::Fire"
    
        FString Left, Right;
        if (FullName.Split(TEXT("::"), &Left, &Right))
        {
        
            return FGameplayTag::RequestGameplayTag(FName("FiveElementType." + Right), false);
        }

        return FGameplayTag::RequestGameplayTag(FName("FiveElementType." + FullName), false);
    }
    
    return DTAG_FIVEELEMENT_NONE;
}