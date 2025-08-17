// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interact.h"
#include "NoticeVolume.generated.h"

class UNoticeVolumeUI;
class UBoxComponent;

UCLASS()
class PROJECTD_API ANoticeVolume : public AActor, public IInteract
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANoticeVolume();

	// component
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* Root;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* Box;

	// widget class
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UNoticeVolumeUI> NoticeVolumeUIClass;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void Interact() override;

protected:
	UPROPERTY()
	UNoticeVolumeUI* NoticeVolumeUI;
	
	UFUNCTION()
	void AddTextWidget();

	UFUNCTION()
	void IfBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void IfEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
