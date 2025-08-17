#include "DPlayerWeaponActor.h"
#include "DAbilitySystemComponent.h"
#include "Components/StaticMeshComponent.h"
#include "NiagaraComponent.h"

ADPlayerWeaponActor::ADPlayerWeaponActor()
{
	PrimaryActorTick.bCanEverTick = false;

	// 메시 생성 및 루트 설정
	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;
	
	DistortionTrailComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("DistortionTrailComponent"));
	DistortionTrailComponent->SetupAttachment(WeaponMesh, FName("FX_Trail_Socket"));

	SwingTrailComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SwingTrailComponent"));
	SwingTrailComponent->SetupAttachment(WeaponMesh);
	SwingTrailComponent->bAutoActivate = false;

	FinalAttackTrailComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FinalAttackTrailComponent"));
	FinalAttackTrailComponent->SetupAttachment(WeaponMesh);
	FinalAttackTrailComponent->bAutoActivate = false; 
}


void ADPlayerWeaponActor::BeginPlay()
{
	Super::BeginPlay();
}
