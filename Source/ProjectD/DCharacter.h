// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"           // ASC 인터페이스
#include "GameplayTagContainer.h"           // GameplayTag 사용을 위해 포함
#include "Engine/DataTable.h"               // UDataTable 사용을 위해 포함
#include "DCharacterAttrData.h"             // FDCharacterAttrData 사용을 위해 포함
#include "Common/FiveElementType.h"         // EFiveElementType가 정의된 헤더 (기존 코드 유지)

#include "DCharacter.generated.h"

UENUM()
enum class ECharacterControlType : uint8
{
    Shoulder,
    Quater
};

class UStatusEffectGASet;
class UDCharacterAttr;

UCLASS(Abstract)
class PROJECTD_API ADCharacter : public ACharacter, public IAbilitySystemInterface
{
    GENERATED_BODY()
    
public:
    ADCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    FORCEINLINE UAnimMontage* GetDeadMontage() const { return DeadMontage; }

protected:
    UPROPERTY(EditDefaultsOnly, Category = "ProjectD", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UDCharacterAttr> BaseAttribute;

    UPROPERTY(EditDefaultsOnly, Category = "ProjectD", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UMaterialInterface> GhostTrailMaterial;


    FTimerHandle HitStopHandle;

    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS")
    TObjectPtr<class UDAbilitySystemComponent> ASC;

    UPROPERTY(EditDefaultsOnly, Category = "GAS")
    TObjectPtr<class UDStatusEffectComponent> SEC;

    void SetFiveElementType(EFiveElementType NewElementType);

public:
    virtual void PossessedBy(AController* NewController) override;
    
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    // Called to bind functionality to input
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
    
    UFUNCTION(BlueprintCallable, meta=(Categories="StatusEffect"))
    virtual void GiveStatusEffect(AActor* Target,FGameplayTag Tag, int Level = 1);
    
    UFUNCTION(BlueprintCallable)
    virtual void ActiveGameplayAbility(FGameplayTag GATag);
    
    UFUNCTION(BlueprintCallable)
    virtual bool CanMove();

    UFUNCTION(BlueprintCallable)
    virtual bool CanAttack();
    
    UPROPERTY(EditDefaultsOnly,BlueprintReadWrite, Category = "ProjectD", meta = (AllowPrivateAccess = "true"))
    EFiveElementType ElementType;
    
    UFUNCTION(BlueprintCallable)
    FGameplayTag GetFiveElementTag(); // DCharacterTags::GetTag를 호출할 것임

    UFUNCTION(BlueprintCallable)
    void SpawnGhost();

    UFUNCTION(BlueprintCallable)
    void ApplyHitStop(float NewPlayRate, float Duration);

    virtual void SetDead();
    void InitializeAttributesFromDataTable();

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
    TObjectPtr<class UAnimMontage> DeadMontage;

    // 캐릭터의 어트리뷰트 데이터를 담는 데이터 테이블
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
    TObjectPtr<class UDataTable> CharacterAttributeDataTable;

    // 데이터 테이블에서 특정 캐릭터의 이름을 찾아 데이터를 가져올 때 사용될 Key
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
    FName CharacterDataTableRowName;

    // 데이터 테이블에서 어트리뷰트를 초기화하는 함수
    void InitializeAttributesFromDataTable() const;
};