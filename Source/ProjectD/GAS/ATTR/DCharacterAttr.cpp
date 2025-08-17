// Fill out your copyright notice in the Description page of Project Settings.

#include "DCharacterAttr.h"
#include "GameplayEffectExtension.h"
#include "AbilitySystemComponent.h"
#include "GAS/DAbilitySystemComponent.h" // UDAbilitySystemComponent 사용을 위해 추가
#include "DCharacterAttrData.h"
#include "DCharacterTags.h"
#include "DTags.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "DGameplayEffectContext.h"
#include "DLogger.h"

UDCharacterAttr::UDCharacterAttr()
    : MaxHealth(100.0f)
    , Health(100.0f)
    , MaxStamina(100.0f)
    , Stamina(100.0f)
    , Attack(0.0f)
    , Defence(0.0f)
    , MoveSpeedRate(0.0f) 
    , AttackSpeedRate(0.0f) 
    , Heal(0.0f)
    , Damage(0.0f)
    , HealRate(0.0f)
{
}

void UDCharacterAttr::InitFromDataTable(const FDCharacterAttrData& Data)
{
    InitMaxHealth(Data.MaxHealth);
    InitHealth(Data.Health > 0.f ? Data.Health : Data.MaxHealth); 
    InitMaxStamina(Data.MaxStamina);
    InitStamina(Data.Stamina > 0.f ? Data.Stamina : Data.MaxStamina); 
    InitAttack(Data.Attack);
    InitDefence(Data.Defence);
    InitMoveSpeedRate(Data.MoveSpeedRate);
    InitAttackSpeedRate(Data.AttackSpeedRate);
    InitHeal(0.f);
    InitDamage(0.f);
    InitHealRate(Data.HealRate);
}

void UDCharacterAttr::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
    Super::PreAttributeBaseChange(Attribute, NewValue);

    if (Attribute == GetDamageAttribute())
    {
        NewValue = FMath::Max(0.f, NewValue); 
    }
    else if (Attribute == GetHealthAttribute())
    {
        NewValue = FMath::Max(0.f, NewValue); 
    }
    else if (Attribute == GetMaxHealthAttribute())
    {
        NewValue = FMath::Max(0.f, NewValue);
    }
    else if (Attribute == GetMaxStaminaAttribute())
    {
        NewValue = FMath::Max(0.f, NewValue);
    }
}

void UDCharacterAttr::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    FGameplayEffectContextHandle Context = Data.EffectSpec.GetContext();
    UAbilitySystemComponent* SourceASC = Context.GetOriginalInstigatorAbilitySystemComponent(); 
    UDAbilitySystemComponent* TargetASC = Cast<UDAbilitySystemComponent>(GetOwningAbilitySystemComponent()); 
    AActor* TargetActor = TargetASC ? TargetASC->GetAvatarActor() : nullptr;
    
    if (Data.EvaluatedData.Attribute == GetDamageAttribute())
    {
        const float FinalDamage = GetDamage();
        SetDamage(0.f); 

        if (FinalDamage > 0.f)
        {
            // 체력 감소
            const float NewHealth = GetHealth() - FinalDamage;
            SetHealth(FMath::Clamp(NewHealth, 0.f, GetMaxHealth()));

            if (TargetASC)
            {
                // --- 핵심 로직 시작 ---
                FGameplayEffectContext* EffectContext = Data.EffectSpec.GetContext().Get();
                if (EffectContext && EffectContext->GetScriptStruct() == FDGameplayEffectContext::StaticStruct())
                {
                    const FDGameplayEffectContext* DContext = static_cast<const FDGameplayEffectContext*>(EffectContext);

                    // Context를 확인하여 넘어지는 공격인지 판별합니다.
                    if (DContext && DContext->bIsKnockdownAttack)
                    {
                        // 강한 공격이면 Knockdown 태그를 부여합니다.
                        TargetASC->AddLooseGameplayTag(DTAG_STATE_KNOCKDOWN);
                    }
                    else
                    {
                        // 일반 공격이면 HitReaction 태그를 부여합니다.
                        // TargetASC->AddLooseGameplayTag(DTAG_STATE_HITREACTION);
                    }
                    // --- 핵심 로직 끝 ---
                }
                else
                {
                   // DLOG_ERROR(TEXT("EffectContext is not FDGameplayEffectContext"));    
                }
               

                if (UDAbilitySystemComponent* MyASC = Cast<UDAbilitySystemComponent>(TargetASC))
                {
                    MyASC->StartHealthRegenDelayTimer();
                }
            }
        }
    }
    else if (Data.EvaluatedData.Attribute == GetHealAttribute())
    {
        const float FinalHeal = GetHeal();
        SetHeal(0.f); 

        if (FinalHeal > 0.f)
        {
            const float NewHealth = GetHealth() + FinalHeal;
            SetHealth(FMath::Clamp(NewHealth, 0.f, GetMaxHealth()));
        }
    }
    
    if (Data.EvaluatedData.Attribute == GetHealthAttribute() || Data.EvaluatedData.Attribute == GetDamageAttribute() || Data.EvaluatedData.Attribute == GetHealAttribute())
    {
        if (GetHealth() <= 0.f && TargetActor && TargetASC)
        {
            const FGameplayTag DeathTag = DTAG_Event_Character_Die; 
            if (!TargetASC->HasMatchingGameplayTag(DeathTag))
            {
                TargetASC->AddLooseGameplayTag(DeathTag);
                
                FGameplayEventData Payload;
                Payload.EventTag = DeathTag;
                Payload.Instigator = SourceASC ? SourceASC->GetAvatarActor() : nullptr; 
                Payload.Target = TargetActor;

                UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(TargetActor, DeathTag, Payload);
            }
        }
    }
    
    // --- 스테미나 처리 ---
    else if (Data.EvaluatedData.Attribute == GetStaminaAttribute())
    {
        const float CurrentStamina = GetStamina();
        const float Delta = Data.EvaluatedData.Magnitude;
    
        if (UAbilitySystemComponent* ASC_Local = GetOwningAbilitySystemComponent()) // 이름 충돌 방지를 위해 ASC_Local 사용
        {
            // 스태미나 감소 시 회복 타이머 시작
            if (Delta < 0.f)
            {
                if (UDAbilitySystemComponent* MyASC = Cast<UDAbilitySystemComponent>(ASC_Local))
                {
                    MyASC->HandleStaminaConsumed(); 
                }
            }
  
            // Exhausted 태그 처리
            const FGameplayTag ExhaustedTag = FGameplayTag::RequestGameplayTag(TEXT("Character.State.StaminaExhausted"));

            if (CurrentStamina <= 0.f)
            {
                if (!ASC_Local->HasMatchingGameplayTag(ExhaustedTag))
                {
                    ASC_Local->AddLooseGameplayTag(ExhaustedTag);
                }
            }
            else
            {
                if (ASC_Local->HasMatchingGameplayTag(ExhaustedTag))
                {
                    ASC_Local->RemoveLooseGameplayTag(ExhaustedTag);
                }
            }
        }
    }
}