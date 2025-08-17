#pragma once
#include "GameplayTagContainer.h"


// second param) bool ErrorIfNotFound
// true: error will be thrown if the tag does not exist
// false: ignored and invalid tag will be return if the tag does not exist

#define DTAG_ITEM_EQUIPMENT FGameplayTag::RequestGameplayTag(FName("Item.Equipment"), false)
#define DTAG_ITEM_EQUIPMENT_CLOTHES_ONEPIECE FGameplayTag::RequestGameplayTag(FName("Item.Equipment.Clothes.Onepiece"), false)
#define DTAG_ITEM_EQUIPMENT_WEAPON_MELEE FGameplayTag::RequestGameplayTag(FName("Item.Equipment.Weapon.Melee"), false)
#define DTAG_ITEM_EQUIPMENT_WEAPON_RANGED FGameplayTag::RequestGameplayTag(FName("Item.Equipment.Weapon.Ranged"), false)

#define DTAG_ITEM_CONSUMABLE_FOOD FGameplayTag::RequestGameplayTag(FName("Item.Consumable.Food"), false)
#define DTAG_ITEM_CONSUMABLE_SCROLL FGameplayTag::RequestGameplayTag(FName("Item.Consumable.scroll"), false)
