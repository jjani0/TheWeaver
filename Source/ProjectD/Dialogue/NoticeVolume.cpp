// Fill out your copyright notice in the Description page of Project Settings.


#include "NoticeVolume.h"

#include "DPlayer.h"
#include "NoticeVolumeUI.h"
#include "Components/BoxComponent.h"

// Sets default values
ANoticeVolume::ANoticeVolume()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>("Root");
	RootComponent = Root;
	
	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	Box->SetupAttachment(RootComponent);

	Box->OnComponentBeginOverlap.AddDynamic(this, &ANoticeVolume::IfBeginOverlap);
	//Box->OnComponentEndOverlap.AddDynamic(this, &ANoticeVolume::IfEndOverlap);
}

// Called when the game starts or when spawned
void ANoticeVolume::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ANoticeVolume::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ANoticeVolume::Interact()
{
	AddTextWidget();
}

void ANoticeVolume::AddTextWidget()
{
	if (NoticeVolumeUIClass)
	{
		NoticeVolumeUI = Cast<UNoticeVolumeUI>(CreateWidget(GetWorld(), NoticeVolumeUIClass));
		if (NoticeVolumeUI)
		{
			NoticeVolumeUI->AddToViewport();
		}
	}
}

/*UNoticeVolumeUI* NV = Cast<UNoticeVolumeUI>(CreateWidget(GetWorld(), NoticeVolumeUIClass));
if (NV)
{
	NV->AddToViewport();
}*/

void ANoticeVolume::IfBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ADPlayer* Player = Cast<ADPlayer>(OtherActor);
	if (Player)
	{
		Interact();
	}
}

void ANoticeVolume::IfEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ADPlayer* Player = Cast<ADPlayer>(OtherActor);
	if (Player && NoticeVolumeUI)
	{
		if (NoticeVolumeUI->IsVisible())
		{
			NoticeVolumeUI->RemoveFromParent();
		}
	}
}


// Tutorial block, talk with NPC, trigger box 
