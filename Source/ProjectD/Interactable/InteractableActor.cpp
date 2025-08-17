// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/InteractableActor.h"

#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AInteractableActor::AInteractableActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// root
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;
	
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetupAttachment(RootComponent);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(CollisionSphere);
	
	InteractWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
	InteractWidget->SetupAttachment(CollisionSphere);
}

// Called when the game starts or when spawned
void AInteractableActor::BeginPlay()
{
	Super::BeginPlay();

	// if the collision sphere is overlapped with the player
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &AInteractableActor::SetInteractWidgetVisible);
	CollisionSphere->OnComponentEndOverlap.AddDynamic(this, &AInteractableActor::SetInteractWidgetInVisible);
	
	InteractWidget->SetVisibility(false);
}

// Called every frame
void AInteractableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (InteractWidget->IsVisible())
	{
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (PlayerController && PlayerController->PlayerCameraManager)
		{
			FVector CameraLocation = PlayerController->PlayerCameraManager->GetCameraLocation();
			FVector ToCamera = CameraLocation - InteractWidget->GetComponentLocation();
			FRotator LookAtRotation = FRotationMatrix::MakeFromX(ToCamera).Rotator();

			InteractWidget->SetWorldRotation(LookAtRotation);
		}
	}
}

void AInteractableActor::Interact()
{
}

void AInteractableActor::SetInteractWidgetVisible(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<APawn>(OtherActor) == UGameplayStatics::GetPlayerPawn(GetWorld(),0))
	{
		bIsOverlapped = true;
		InteractWidget->SetVisibility(true);
	}
}

void AInteractableActor::SetInteractWidgetInVisible(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (Cast<APawn>(OtherActor) == UGameplayStatics::GetPlayerPawn(GetWorld(),0))
	{
		bIsOverlapped = false;
		InteractWidget->SetVisibility(false);
	}
}
