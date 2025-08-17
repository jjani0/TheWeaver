
#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "NiagaraSystem.h"       
#include "NiagaraComponent.h"    
#include "DANSMonsterWeaponEffect.generated.h"


UCLASS(meta=(DisplayName="DANSMonsterWeaponEffect"))
class PROJECTD_API UDANSMonsterWeaponEffect : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	UDANSMonsterWeaponEffect();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
	TObjectPtr<UNiagaraSystem> NiagaraTemplate;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
	FName SocketName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Niagara")
	bool bIsLeftHandWeapon;

protected:
	UPROPERTY(Transient)
	TObjectPtr<UNiagaraComponent> SpawnedNiagaraComponent;

public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;

	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override; // <-- EventReference 추가
	
	virtual FString GetNotifyName_Implementation() const override;
};