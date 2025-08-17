// Fill out your copyright notice in the Description page of Project Settings.


#include "DLockOnComponent.h"
#include "DLockOnTargetInterface.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

// Called when the game starts
void UDLockOnComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
}

// Sets default values for this component's properties
UDLockOnComponent::UDLockOnComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called every frame
void UDLockOnComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                      FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (IsLockOn())
	{
		if (!TargetActor->IsValidLowLevel())
		{
			ClearTarget();
			return;
		}
		
		// 타겟이 너무 멀어지면 락온 해제
		if (FVector::DistSquared(GetOwner()->GetActorLocation(), TargetActor->GetActorLocation()) > LockOnCancelDistance * LockOnCancelDistance)
		{
			ClearTarget();
			return;
		}

		// 타겟팅 할 수 없는 상태이다.
		if (!IDLockOnTargetInterface::Execute_CanBeTargeted(TargetActor))
		{
			ClearTarget();
			return;
		}
		
		
		UpdateRotationToTarget(DeltaTime);
	}
}

bool UDLockOnComponent::IsLockOn() const
{
	return bIsLockOn;
}

bool UDLockOnComponent::IsTargetVisibleToCamera(AActor* Target) const
{
	if (!Target) return false;

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC) return false;

	return PC->LineOfSightTo(Target);
}

float UDLockOnComponent::GetScreenDistanceFromCenter(AActor* Target) const
{
    if (!Target) return 1.f;

    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (!PC || !GEngine || !GEngine->GameViewport) return 1.f;

    FVector2D ScreenPos;
    if (!PC->ProjectWorldLocationToScreen(Target->GetActorLocation(), ScreenPos))
        return 1.f;

    FVector2D ViewportSize;
    GEngine->GameViewport->GetViewportSize(ViewportSize);

    FVector2D ScreenCenter = ViewportSize * 0.5f;
    float Dist = FVector2D::Distance(ScreenPos, ScreenCenter);

    return Dist / ViewportSize.GetMin();
}

AActor* UDLockOnComponent::FindBestTarget()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (!PC) return nullptr;

    FVector CameraLoc;
    FRotator CameraRot;
    PC->GetPlayerViewPoint(CameraLoc, CameraRot);

    float MaxDistanceSqr = MaxLockOnDistance * MaxLockOnDistance;

    AActor* BestTarget = nullptr;
    float BestScore = FLT_MAX;

    // 모든 액터 가져오기 (필요시 필터링 강화 가능)
    TArray<AActor*> PotentialTargets;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), PotentialTargets);

    for (AActor* Candidate : PotentialTargets)
    {
        if (!Candidate || Candidate == GetOwner()) continue;

        // 인터페이스 구현 확인
        if (!Candidate->GetClass()->ImplementsInterface(UDLockOnTargetInterface::StaticClass()))
            continue;

        // 인터페이스 CanBeTargeted 체크
        if (!IDLockOnTargetInterface::Execute_CanBeTargeted(Candidate))
            continue;

        // 거리 검사
        float DistSqr = FVector::DistSquared(CameraLoc, Candidate->GetActorLocation());
        if (DistSqr > MaxDistanceSqr)
            continue;

        // 시야 검사
        if (!PC->LineOfSightTo(Candidate))
            continue;

        // 화면 중심 거리 계산
        float ScreenDist = GetScreenDistanceFromCenter(Candidate);
        if (ScreenDist > MaxScreenRadius)
            continue;

        if (ScreenDist < BestScore)
        {
            BestScore = ScreenDist;
            BestTarget = Candidate;
        }
    }

    return BestTarget;
}

void UDLockOnComponent::ClearTarget()
{
    TargetActor = nullptr;
    bIsLockOn = false;

	ACharacter* OwnerCharacter = GetOwner<ACharacter>();
	if (OwnerCharacter)
	{
		OwnerCharacter->bUseControllerRotationYaw = false;
		UCharacterMovementComponent* MovementComp = OwnerCharacter->GetCharacterMovement();
		if (MovementComp)
		{
			MovementComp->bOrientRotationToMovement = true;
		}
	}
}

void UDLockOnComponent::LockOnTarget(AActor* InTargetActor)
{
    if (InTargetActor)
    {
        TargetActor = InTargetActor;
        bIsLockOn = true;
    	
    	ACharacter* OwnerCharacter = GetOwner<ACharacter>();
    	if (OwnerCharacter)
    	{
    		OwnerCharacter->bUseControllerRotationYaw = true;

    		UCharacterMovementComponent* MovementComp = OwnerCharacter->GetCharacterMovement();
    		if (MovementComp)
    		{
    			MovementComp->bOrientRotationToMovement = false;
    		}
    	}
    }
    else
    {
        ClearTarget();
    }
}

void UDLockOnComponent::ToggleLockOn()
{
	if (bIsLockOn)
	{
		ClearTarget();
	}
	else
	{
		AActor* BestTarget = FindBestTarget();
		if (BestTarget)
		{
			LockOnTarget(BestTarget);
		}
	}
}

void UDLockOnComponent::UpdateRotationToTarget(float DeltaTime)
{
    if (!bIsLockOn) return;

    AActor* Owner = GetOwner();
    if (!Owner || !TargetActor) return;

    FVector OwnerLocation = Owner->GetActorLocation();
    FVector TargetLocation = TargetActor->GetActorLocation();

    // 수평 방향 벡터 계산
    FVector Direction = TargetLocation - OwnerLocation;
    Direction.Z = 0.f;

    if (Direction.IsNearlyZero()) return;

    FRotator DesiredRotation = Direction.Rotation();
    FRotator CurrentRotation = Owner->GetActorRotation();

    FRotator NewRotation = FMath::RInterpTo(CurrentRotation, DesiredRotation, DeltaTime, LockOnRotationSpeed);
    //Owner->SetActorRotation(NewRotation);

	AController* Controller = Cast<AController>(Owner->GetInstigatorController());
	if (Controller)
	{
		Controller->SetControlRotation(NewRotation);
	}
}
