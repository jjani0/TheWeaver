// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionId.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EInputActionId : uint8
{
	// 이동
	Move         = 0 UMETA(DisplayName = "Move"),         
	// 점프
	Jump         UMETA(DisplayName = "Jump"),
	// 빠른 달리기 (스태미나 소모 등)
	Sprint       UMETA(DisplayName = "Sprint"),
	// 앉기
	Crouch       UMETA(DisplayName = "Crouch"),       
	// 기본 공격
	Attack       UMETA(DisplayName = "Attack"),        
	// 회피
	Dodge        UMETA(DisplayName = "Dodge"),        
	// 막기
	Block        UMETA(DisplayName = "Block"),          
	// 무기 스왑
	WeaponSwap	 UMETA(DisplayName = "Weapon Swap"),	
	// 장착/해제
	EquipUnequip UMETA(DisplayName = "Equip/Unequip"), 
	// 장착
	Equip		 UMETA(DisplayName = "Equip"),			
	// 장착
	UnEquip		 UMETA(DisplayName = "UnEquip"),
};

