// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"
#include "DGameplayEffectContext.generated.h"

USTRUCT()
struct PROJECTD_API FDGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

public:
	// 이 공격이 넘어지는 공격인지 여부를 저장할 변수
	UPROPERTY()
	bool bIsKnockdownAttack = false;

	/** FGameplayEffectContext를 복제하고 필요한 데이터를 복사하는 필수 함수들 */
	virtual UScriptStruct* GetScriptStruct() const override;

	// 깊은 복사 
	virtual FDGameplayEffectContext* Duplicate() const override;

	// 네트워크를 통해 데이터를 동기화하기 위한 함수
	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess);
protected:
};

// NetSerialize 함수를 위한 템플릿 전문화 (보일러플레이트 코드)
template<>
struct TStructOpsTypeTraits<FDGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FDGameplayEffectContext>
{
	enum 
	{
		WithNetSerializer = true,
		WithCopy = true
	};
};
