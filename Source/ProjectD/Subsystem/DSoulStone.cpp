// Fill out your copyright notice in the Description page of Project Settings.


#include "DSoulStone.h"

#include "DPlayer.h"
#include "DCharacterTags.h"
#include "Components/SphereComponent.h"

// Sets default values
ADSoulStone::ADSoulStone()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 수집 충돌 (Root)
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	RootComponent = Collision;
	Collision->InitSphereRadius(60.f);
	Collision->SetCollisionProfileName(TEXT("SoulStone"));

	// 감지 충돌 (별도)
	DetectionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphere"));
	DetectionSphere->SetupAttachment(RootComponent);
	DetectionSphere->InitSphereRadius(600.f);
	DetectionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DetectionSphere->SetCollisionObjectType(ECC_WorldDynamic);
	DetectionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	DetectionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	
	// 메쉬
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, -30.f));

	// 디폴트 값
	ElementType = DTAG_FIVEELEMENT_NONE;
	Amount = 1;

	HomingSpeed = 450.f;
	
	TargetPlayer = nullptr;
}

// Called when the game starts or when spawned
void ADSoulStone::BeginPlay()
{
	Super::BeginPlay();

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ADSoulStone::OnOverlapPlayer);
	DetectionSphere->OnComponentBeginOverlap.AddDynamic(this, &ADSoulStone::OnDetectPlayer);
	
	TArray<AActor*> OverlappingActors;
	DetectionSphere->GetOverlappingActors(OverlappingActors, ADCharacter::StaticClass());

	for (AActor* Actor : OverlappingActors)
	{
		// Overlap 로직 직접 호출
		OnDetectPlayer(DetectionSphere, Actor, nullptr, 0, false, FHitResult());
	}
	
}

// Called every frame
void ADSoulStone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (TargetPlayer)
	{
		FVector Direction = (TargetPlayer->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		SetActorLocation(GetActorLocation() + (Direction * HomingSpeed * DeltaTime));

		HomingSpeed += (DeltaTime * 150);

		if (Direction.Size() < 1.f)
		{
			TargetPlayer->AddSoulStone(ElementType, Amount);
			TargetPlayer = nullptr;
			Amount = 0;
			SetLifeSpan(0.01f);
		}
	}
}


void ADSoulStone::OnDetectPlayer(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
								  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
								  bool bFromSweep, const FHitResult& SweepResult)
{
	if (!TargetPlayer)
	{
		ADPlayer* Player = Cast<ADPlayer>(OtherActor);
		if (Player)
		{
			TargetPlayer = Player;
		}
	}
}

void ADSoulStone::OnOverlapPlayer(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 플레이어의 영혼석 소지량 증가.
	// 액터가 제거되기 전에 한번더 먹어지는 문제가 발생했는데. Amount가 0일때는 안먹어지도록 수정.
	if (OtherActor == TargetPlayer && Amount != 0)
	{
		TargetPlayer->AddSoulStone(ElementType, Amount);
		TargetPlayer = nullptr;
		Amount = 0;
		SetLifeSpan(0.01f);
	}
}