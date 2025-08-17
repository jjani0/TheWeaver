// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "DATInstallMagicCircle.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnConfirmed, const FVector&, Location);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCanceled);

//DECALTE_DYNAMIC_MULTICAST_DELEGATE(FOnCanceled);
class UDecalComponent;
/**
 * 
 */
UCLASS()
class PROJECTD_API UDATInstallMagicCircle : public UAbilityTask
{
	GENERATED_BODY()

	void TickTask(float DeltaTime) override;
	void Activate() override;
	void OnDestroy(bool bInOwnerFinished);

	void RenderMaginCircle(float DeltaTime);

	UMaterialInterface* DecalMaterial;
	UDecalComponent* DecalMaginCircle;
	APlayerController* PC;
	
	float Radius;
	float MinDistance;
	float MaxDistance;
	FVector CurDecalLocation;
	
public:
	UDATInstallMagicCircle();
	
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DefaultToSelf = "OwningAbility"))
	static UDATInstallMagicCircle* CreateATInstallMagicCircle(UGameplayAbility* OwningAbility, FName TaskInstanceName, 
		UMaterialInterface* DecalMagicCircle, float Radius, float InMaxDistance = 50.f );
	
	FVector ConfirmMaginCircle();
	void CancelMagicCircle();
};
