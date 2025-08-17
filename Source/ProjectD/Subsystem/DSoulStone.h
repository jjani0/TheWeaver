// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "DSoulStone.generated.h"
class USphereComponent;
class ADPlayer;

UCLASS()
class PROJECTD_API ADSoulStone : public AActor
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<ADPlayer> TargetPlayer;
	
public:
	// Sets default values for this actor's properties
	ADSoulStone();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* DetectionSphere;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* Collision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SoulStone", meta = (Categories = "FiveElementType"))
	float HomingSpeed;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY()
	FName ItemID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoulStone", meta = (Categories = "FiveElementType"))
	FGameplayTag ElementType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoulStone")
	int32 Amount;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnDetectPlayer(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	                    int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapPlayer(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
							int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
};
