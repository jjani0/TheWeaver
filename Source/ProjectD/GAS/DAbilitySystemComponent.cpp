// Fill out your copyright notice in the Description page of Project Settings.
#include "DAbilitySystemComponent.h"
#include "DCharacter.h"
#include "DCharacterAttr.h"
#include "DGameplayAbility.h"
#include "DPlayerTags.h"
#include "DGameplayEffectContext.h"
#include "GameplayEffectTypes.h"

UDAbilitySystemComponent::UDAbilitySystemComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UDAbilitySystemComponent::BeginPlay()
{
    Super::BeginPlay();
    
    OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(
       this, &UDAbilitySystemComponent::OnGameplayEffedAdded);
}

void UDAbilitySystemComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UDAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
    Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

    if (InAvatarActor)
    {
       ADCharacter* DChar = Cast<ADCharacter>(InAvatarActor);
       if (DChar)
       {
          FGameplayTag ElementTag = DChar->GetFiveElementTag();

          this->RemoveLooseGameplayTag(ElementTag);
          this->AddLooseGameplayTag(ElementTag);
       }
    }
}

void UDAbilitySystemComponent::OnGameplayEffedAdded(UAbilitySystemComponent* ASC, const FGameplayEffectSpec& Spec,
    FActiveGameplayEffectHandle Handle) const
{
    FGameplayTagContainer GrantedTags;
    Spec.GetAllGrantedTags(GrantedTags);
    
    if (GrantedTags.HasTag(DTAG_COOLDOWN))
    {
       for (const FGameplayTag& Tag : GrantedTags)
       {
          if (Tag.MatchesTag(DTAG_COOLDOWN))
          {
             CooldownDelegates.Broadcast(Tag);
             break;
          }
       }
    }
}

FGameplayEffectContextHandle UDAbilitySystemComponent::MakeEffectContext() const
{
	return FGameplayEffectContextHandle(new FDGameplayEffectContext());
}

bool UDAbilitySystemComponent::GetCooldownTimeByTag(const FGameplayTag& CooldownTag, float& OutTimeRemaining, float& OutDuration)
{
    OutTimeRemaining = 0.f;
    OutDuration = 0.f;

    if (!CooldownTag.IsValid()) return false;

    FGameplayTagContainer TagContainer;
    TagContainer.AddTag(CooldownTag);

    FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(TagContainer);

    TArray<TPair<float, float>> TimePairs = GetActiveEffectsTimeRemainingAndDuration(Query);

    if (TimePairs.Num() > 0)
    {
       OutTimeRemaining = TimePairs[0].Key;
       OutDuration = TimePairs[0].Value;
       return true;
    }

    return false;
}

void UDAbilitySystemComponent::HandleStaminaConsumed()
{
    // 기존 스테미나 재생 타이머들을 모두 클리어
    GetWorld()->GetTimerManager().ClearTimer(StaminaRegenDelayTimerHandle);
    GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTickTimerHandle);

    // 스테미나 재생 딜레이 타이머 시작
    GetWorld()->GetTimerManager().SetTimer(
       StaminaRegenDelayTimerHandle, // 스테미나 전용 딜레이 타이머 핸들 사용
       this,
       &UDAbilitySystemComponent::BeginStaminaRegen,
       StaminaRegenDelay, // 스테미나 전용 딜레이 변수 사용
       false
    );
}

void UDAbilitySystemComponent::BeginStaminaRegen()
{
    // 스테미나 재생 틱 타이머 시작
    GetWorld()->GetTimerManager().SetTimer(
       StaminaRegenTickTimerHandle, // 스테미나 전용 틱 타이머 핸들 사용
       this,
       &UDAbilitySystemComponent::ApplyStaminaRegen,
       StaminaRegenInterval, // 스테미나 전용 틱 간격 변수 사용
       true
    );
}

void UDAbilitySystemComponent::ApplyStaminaRegen()
{
    if (!StaminaRegenEffectClass)
    {
       // UE_LOG(LogTemp, Warning, TEXT("StaminaRegenEffectClass is null in ApplyStaminaRegen!")); // 디버깅용
       return;
    }

    FGameplayEffectContextHandle Context = MakeEffectContext();
    FGameplayEffectSpecHandle Spec = MakeOutgoingSpec(StaminaRegenEffectClass, 1.f, Context); // 재생량은 GameplayEffect에서 설정

    if (Spec.IsValid())
    {
       ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
       // UE_LOG(LogTemp, Log, TEXT("Applied Stamina Regen Effect. Current Stamina: %.2f"), GetNumericAttribute(UDCharacterAttr::GetStaminaAttribute())); // 디버깅용
    }
    // else { UE_LOG(LogTemp, Warning, TEXT("Stamina Regen Spec is not valid!")); } // 디버깅용
    
    const float Current = GetNumericAttribute(UDCharacterAttr::GetStaminaAttribute());
    const float Max = GetNumericAttribute(UDCharacterAttr::GetMaxStaminaAttribute());
    // UE_LOG(LogTemp, Log, TEXT("Stamina: %.2f / %.2f"), Current, Max); // 디버깅용
    if (Current >= Max)
    {
       StopStaminaRegen();
       // UE_LOG(LogTemp, Log, TEXT("Stamina reached max, stopping regen.")); // 디버깅용
    }
}

void UDAbilitySystemComponent::StopStaminaRegen()
{
    // 스테미나 재생 틱 타이머만 클리어
    GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTickTimerHandle);
    // 필요하다면 스테미나 딜레이 타이머도 여기서 클리어할 수 있지만, HandleStaminaConsumed에서 이미 클리어함.
    // GetWorld()->GetTimerManager().ClearTimer(StaminaRegenDelayTimerHandle); 
}

void UDAbilitySystemComponent::MaxHeal()
{
	if (MaxHealEffectClass)
	{
		FGameplayEffectContextHandle Context = MakeEffectContext();
		FGameplayEffectSpecHandle Spec = MakeOutgoingSpec(MaxHealEffectClass, 1.f, Context);
		if (Spec.IsValid())
		{
			ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
		}
	}
}

void UDAbilitySystemComponent::Heal(float HealLevel)
{
    if (HealEffectClass)
    {
       FGameplayEffectContextHandle Context = MakeEffectContext();
       FGameplayEffectSpecHandle Spec = MakeOutgoingSpec(HealEffectClass, HealLevel, Context);
       if (Spec.IsValid())
       	{
          ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
       	}
    }
}

void UDAbilitySystemComponent::StartHealthRegenDelayTimer()
{
    // 기존 체력 재생 타이머들을 모두 클리어
    GetWorld()->GetTimerManager().ClearTimer(HealthRegenDelayTimerHandle);
    GetWorld()->GetTimerManager().ClearTimer(HealthRegenTickTimerHandle);

    // 체력 재생 딜레이 타이머 시작
    GetWorld()->GetTimerManager().SetTimer(
       HealthRegenDelayTimerHandle, // 체력 전용 딜레이 타이머 핸들 사용
       this,
       &UDAbilitySystemComponent::BeginHealthRegen,
       HealthRegenDelay, // 체력 전용 딜레이 변수 사용
       false
    );
}

void UDAbilitySystemComponent::BeginHealthRegen()
{
    // 체력 재생 틱 타이머 시작
    GetWorld()->GetTimerManager().SetTimer(
       HealthRegenTickTimerHandle, // 체력 전용 틱 타이머 핸들 사용
       this,
       &UDAbilitySystemComponent::ApplyHealthRegen,
       HealthRegenInterval, // 체력 전용 틱 간격 변수 사용
       true
    );
}

void UDAbilitySystemComponent::ApplyHealthRegen()
{
    if (!HealthRegenEffectClass)
    {
       // UE_LOG(LogTemp, Warning, TEXT("HealthRegenEffectClass is null in ApplyHealthRegen!")); // 디버깅용
       return;
    }
    
    const float CurrentHealRate = GetNumericAttribute(UDCharacterAttr::GetHealRateAttribute());

    if (CurrentHealRate <= 0.f)
    {
        StopHealthRegen();
        // UE_LOG(LogTemp, Warning, TEXT("CurrentHealRate is zero or less, stopping health regen.")); // 디버깅용
        return;
    }

    FGameplayEffectContextHandle Context = MakeEffectContext();
    FGameplayEffectSpecHandle Spec = MakeOutgoingSpec(HealthRegenEffectClass, CurrentHealRate, Context);

    if (Spec.IsValid())
    {
       ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
       // UE_LOG(LogTemp, Log, TEXT("Applied Health Regen Effect. Current Health: %.2f"), GetNumericAttribute(UDCharacterAttr::GetHealthAttribute())); // 디버깅용
    }
    // else { UE_LOG(LogTemp, Warning, TEXT("Health Regen Spec is not valid!")); } // 디버깅용
    
    const float CurrentHealth = GetNumericAttribute(UDCharacterAttr::GetHealthAttribute());
    const float MaxHealth = GetNumericAttribute(UDCharacterAttr::GetMaxHealthAttribute());
    // UE_LOG(LogTemp, Log, TEXT("Health: %.2f / %.2f"), CurrentHealth, MaxHealth); // 디버깅용
    if (CurrentHealth >= MaxHealth)
    {
       StopHealthRegen();
       // UE_LOG(LogTemp, Log, TEXT("Health reached max, stopping regen.")); // 디버깅용
    }
}

void UDAbilitySystemComponent::StopHealthRegen()
{
    // 체력 재생 틱 타이머만 클리어
    GetWorld()->GetTimerManager().ClearTimer(HealthRegenTickTimerHandle);
    // 필요하다면 체력 딜레이 타이머도 여기서 클리어할 수 있지만, StartHealthRegenDelayTimer에서 이미 클리어함.
    // GetWorld()->GetTimerManager().ClearTimer(HealthRegenDelayTimerHandle);
}