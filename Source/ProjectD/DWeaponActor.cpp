#include "DWeaponActor.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "DPlayerTags.h"
#include "DTags.h"
#include "NiagaraComponent.h"

ADWeaponActor::ADWeaponActor()
{
	PrimaryActorTick.bCanEverTick = false;

	DWeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = DWeaponMesh;

	DWeaponCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollisionBox"));
	DWeaponCollisionBox->SetupAttachment(RootComponent);
	
	DWeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	DWeaponCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADWeaponActor::OnCollisionBoxBeginOverlap);
	DWeaponCollisionBox->OnComponentEndOverlap.AddDynamic(this, &ADWeaponActor::OnCollisionBoxEndOverlap);
}

void ADWeaponActor::OnCollisionBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//예외처리
	if (OtherActor == GetOwner() || !OtherActor)
	{
		return;
	}
	if (HitActors.Contains(OtherActor))
	{
		return;
	}

	HitActors.Add(OtherActor);
	FVector ImpactPoint;
	
	if (OtherComp)
	{ OtherComp->GetClosestPointOnCollision(OverlappedComponent->GetComponentLocation(), ImpactPoint, SweepResult.BoneName);
	}
	else
	{
		ImpactPoint = OtherActor->GetActorLocation();
	}
	if (HitVFX)
	{
		UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation( GetWorld(),HitVFX,ImpactPoint);
		if (NiagaraComp)
		{
			NiagaraComp->SetWorldScale3D(FVector(4.0f, 4.0f, 4.0f));
		}
	}
	
	OnWeaponHitTarget.ExecuteIfBound(OtherActor);
}

void ADWeaponActor::OnCollisionBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnWeaponPulledFromTarget.ExecuteIfBound(OtherActor);
}

void ADWeaponActor::ClearHitActors()
{
	HitActors.Empty();
}

void ADWeaponActor::DWeaponEnableCollisionBox()
{
	ClearHitActors();

	TArray<AActor*> InitialOverlaps;
	DWeaponCollisionBox->GetOverlappingActors(InitialOverlaps);
	for (AActor* OverlappingActor : InitialOverlaps)
	{
		HitActors.AddUnique(OverlappingActor);
	}
	DWeaponCollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	DWeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ADWeaponActor::DWeaponDisableCollisionBox() const
{
	DWeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}