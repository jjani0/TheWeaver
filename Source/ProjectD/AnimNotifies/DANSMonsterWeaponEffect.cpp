
#include "DANSMonsterWeaponEffect.h" 
#include "NiagaraFunctionLibrary.h"       
#include "Components/StaticMeshComponent.h" 
#include "Components/SkeletalMeshComponent.h" 
#include "DMonster.h"     
#include "DWeaponActor.h" 


UDANSMonsterWeaponEffect::UDANSMonsterWeaponEffect() 
{
	SocketName = "None"; 
	NiagaraTemplate = nullptr;
	bIsLeftHandWeapon = false;
}

void UDANSMonsterWeaponEffect::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) 
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!NiagaraTemplate)
	{
		return;
	}
	if (SocketName == NAME_None)
	{
		return;
	}
	if (!MeshComp)
	{
		return;
	}

	ADMonster* Monster = Cast<ADMonster>(MeshComp->GetOwner());
	if (!Monster)
	{
		return;
	}

	ADWeaponActor* TargetWeapon = nullptr;
	if (bIsLeftHandWeapon)
	{
		TargetWeapon = Monster->CurrentWeaponLeft;
	}
	else
	{
		TargetWeapon = Monster->CurrentWeaponRight;
	}

	if (!TargetWeapon)
	{
		return;
	}

	UStaticMeshComponent* WeaponMeshComponent = TargetWeapon->GetWeaponMesh();
	if (!WeaponMeshComponent)
	{
		return;
	}
    if (!WeaponMeshComponent->DoesSocketExist(SocketName))
    {
        return;
    }


	SpawnedNiagaraComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
		NiagaraTemplate,
		WeaponMeshComponent,
		SocketName,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		EAttachLocation::SnapToTarget,
		true,
		true,
		ENCPoolMethod::None,
		true
	);
}

void UDANSMonsterWeaponEffect::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) // <-- EventReference 추가
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (SpawnedNiagaraComponent && SpawnedNiagaraComponent->IsValidLowLevelFast())
	{
		SpawnedNiagaraComponent->Deactivate();
	}
	SpawnedNiagaraComponent = nullptr;
}

FString UDANSMonsterWeaponEffect::GetNotifyName_Implementation() const 
{
    if (NiagaraTemplate)
    {
        return FString::Printf(TEXT("DANS Weapon: %s (%s)"), *NiagaraTemplate->GetName(), bIsLeftHandWeapon ? TEXT("Left") : TEXT("Right"));
    }
    return "DANS Weapon Effect";
}