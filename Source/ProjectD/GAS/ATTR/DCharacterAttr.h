// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Engine/DataTable.h" 
#include "DCharacterAttrData.h" // 이 경로에 DCharacterAttributeData.h 파일이 있다고 가정

#include "DCharacterAttr.generated.h"


#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
    
/**
 * */
UCLASS()
class PROJECTD_API UDCharacterAttr : public UAttributeSet
{
    GENERATED_BODY()

public:
    // 생성자
    UDCharacterAttr();

    // 데이터 테이블에서 값을 로드하여 어트리뷰트를 초기화하는 함수
    // !!! const 키워드를 제거합니다. 이 함수는 멤버 변수를 수정합니다. !!!
    void InitFromDataTable(const FDCharacterAttrData& Data); 

    // 기존 함수들은 유지
    virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
    virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData &Data) override;
    
protected:
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData MaxHealth;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData Health;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData MaxStamina;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData Stamina;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData Attack;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData Defence;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData MoveSpeedRate;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData AttackSpeedRate;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData Heal;
    
    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData Damage;

    UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
    FGameplayAttributeData HealRate;
    
public:
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, MaxHealth)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, Health)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, MaxStamina)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, Stamina)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, Attack)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, Defence)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, MoveSpeedRate)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, AttackSpeedRate)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, Heal)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, Damage)
    ATTRIBUTE_ACCESSORS(UDCharacterAttr, HealRate)
};