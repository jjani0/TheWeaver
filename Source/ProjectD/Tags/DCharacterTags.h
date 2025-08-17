#pragma once

#include "GameplayTagContainer.h"

// 캐릭터 상태
#define DTAG_Event_Character_Die FGameplayTag::RequestGameplayTag(FName("Event.Character.Die"))

// 캐릭터 오행
#define DTAG_FIVEELEMENT_CATEGORY FGameplayTag::RequestGameplayTag(FName("FiveElementType"), false)
#define DTAG_FIVEELEMENT_FIRE FGameplayTag::RequestGameplayTag(FName("FiveElementType.Fire"), false)
#define DTAG_FIVEELEMENT_WATER FGameplayTag::RequestGameplayTag(FName("FiveElementType.Water"), false)
#define DTAG_FIVEELEMENT_WOOD FGameplayTag::RequestGameplayTag(FName("FiveElementType.Wood"), false)
#define DTAG_FIVEELEMENT_METAL FGameplayTag::RequestGameplayTag(FName("FiveElementType.Metal"), false)
#define DTAG_FIVEELEMENT_EARTH FGameplayTag::RequestGameplayTag(FName("FiveElementType.Earth"), false)
#define DTAG_FIVEELEMENT_NONE FGameplayTag::RequestGameplayTag(FName("FiveElementType.None"), false)
