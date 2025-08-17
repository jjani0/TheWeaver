// Fill out your copyright notice in the Description page of Project Settings.


#include "DGameplayEffectContext.h"

bool FDGameplayEffectContext::NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess)
{
	// 부모 클래스의 NetSerialize를 먼저 호출
	Super::NetSerialize(Ar, Map, bOutSuccess);

	// bIsKnockdownAttack 변수를 네트워크를 통해 동기화
	Ar << bIsKnockdownAttack;

	return true;
}

// .h 파일에 선언된 필수 함수들을 구현합니다.
UScriptStruct* FDGameplayEffectContext::GetScriptStruct() const
{
	return FDGameplayEffectContext::StaticStruct();
}

FDGameplayEffectContext* FDGameplayEffectContext::Duplicate() const
{
	FDGameplayEffectContext* NewContext = new FDGameplayEffectContext();
	*NewContext = *this;
	if (GetHitResult())
	{
		// HitResult는 포인터이므로, 깊은 복사가 필요합니다.
		NewContext->AddHitResult(*GetHitResult(), true);
	}
	return NewContext;
}