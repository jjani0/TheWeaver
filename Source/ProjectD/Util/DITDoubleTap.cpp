// Fill out your copyright notice in the Description page of Project Settings.


#include "Util/DITDoubleTap.h"
#include "EnhancedPlayerInput.h"

ETriggerState UDITDoubleTap::UpdateState_Implementation(const UEnhancedPlayerInput* PlayerInput,
	FInputActionValue ModifiedValue, float DeltaTime)
{
	if (IsActuated(ModifiedValue))
	{
		const float CurrentTime = PlayerInput->GetOuter()->GetWorld()->GetTimeSeconds();
		if (CurrentTime - LastTapTime < Delay)
		{
			// 마지막 탭 이후 Delay 시간 안에 다시 탭이 발생했으므로 'Triggered' 상태가 됨
			LastTapTime = 0.0f; // 초기화하여 3번 연속 탭 방지
			return ETriggerState::Triggered;
		}
		
		LastTapTime = CurrentTime;
		// "아직 진행 중" 상태를 반환하여 다음 입력을 기다립니다.
		return ETriggerState::Ongoing;
	}

	// 키를 누르고 있지 않거나, 아직 더블 탭이 아님
	return ETriggerState::None;
}
