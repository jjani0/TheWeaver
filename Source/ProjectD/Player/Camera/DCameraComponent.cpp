// Fill out your copyright notice in the Description page of Project Settings.


#include "DCameraComponent.h"

void UDCameraComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	FOVChange(DeltaTime);
}

void UDCameraComponent::BeginPlay()
{
	Super::BeginPlay();

	FOVData.OriginFOV = FieldOfView;

}

void UDCameraComponent::FOVChange(float DeltaTime)
{
	if (FOVData.bFOVChange)
	{
		// TargetFOV로 변경하자.
		if (FOVData.bTargetFOVChange)
		{
			// Origin -> Target으로 바꿀건데. 속도는 TargetSpeed 이용해서.
			FieldOfView = FMath::FInterpTo (FieldOfView, FOVData.TargetFOV, DeltaTime, FOVData.TargetSpeed);

			if (FMath::IsNearlyEqual(FieldOfView, FOVData.TargetFOV, 1.f))
			{
				FieldOfView = FOVData.TargetFOV;
				FOVData.bTargetFOVChange = false;
			}
		}
		else if (0 < FOVData.OriginSpeed)
		{
			if (FMath::IsNearlyEqual(FieldOfView, FOVData.OriginFOV, 1.f))
			{
				FieldOfView = FOVData.OriginFOV;
				FOVData.bFOVChange = false;
			}
			else
			{
				FieldOfView = FMath::FInterpTo (FieldOfView, FOVData.OriginFOV, DeltaTime, FOVData.OriginSpeed);
			}
		}
	}
}

void UDCameraComponent::SetFieldOfView(float InFieldOfView)
{
	Super::SetFieldOfView(InFieldOfView);

	FOVData.OriginFOV = FieldOfView;
}


void UDCameraComponent::FOVDeltaEffect(float InDeltaFOV, float InTargetSpeed, float InOriginSpeed)
{
	FOVData.TargetFOV = FOVData.OriginFOV + InDeltaFOV;
	FOVData.TargetSpeed = InTargetSpeed;
	FOVData.OriginSpeed = InOriginSpeed;
	
	FOVData.bFOVChange = true;
	FOVData.bTargetFOVChange = true;
}


