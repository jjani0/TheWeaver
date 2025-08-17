// Fill out your copyright notice in the Description page of Project Settings.


#include "DSkillQuickSlotHUD.h"
#include "SkillQuickSlot.h"
#include "Components/ProgressBar.h"
#include "SkillTree/SkillSlot.h"

void UDSkillQuickSlotHUD::NativeConstruct()
{
	Super::NativeConstruct();

	bPlaySwitch = true;
}

void UDSkillQuickSlotHUD::SwitchSkillSlot()
{
	PlayAnimation(SwitchSkillSlotAnim, 0.f, 1,
		bPlaySwitch? EUMGSequencePlayMode::Reverse : EUMGSequencePlayMode::Forward
		);

	// 
	if (bPlaySwitch) bPlaySwitch = false;
	else bPlaySwitch = true;
}

void UDSkillQuickSlotHUD::ClickSkillQuickSlot(int32 SlotIndex)
{
	// consider type A/B and SlotIndex
	switch (SlotIndex)
	{
	case 1:
		if (bPlaySwitch) QuickSlotA1->UseSkill();
		else QuickSlotB1->UseSkill();
		break;
	case 2:
		if (bPlaySwitch) QuickSlotA2->UseSkill();
		else QuickSlotB2->UseSkill();
		break;
	case 3:
		if (bPlaySwitch) QuickSlotA3->UseSkill();
		else QuickSlotB3->UseSkill();
		break;
	case 4:
		if (bPlaySwitch) QuickSlotA4->UseSkill();
		else QuickSlotB4->UseSkill();
		break;
	default: ;
	}
}

void UDSkillQuickSlotHUD::SetAbilitySystemComponent(AActor* InOwner)
{
	Super::SetAbilitySystemComponent(InOwner);

	QuickSlotA1->SetAbilitySystemComponent(InOwner);
	QuickSlotA2->SetAbilitySystemComponent(InOwner);
	QuickSlotA3->SetAbilitySystemComponent(InOwner);
	QuickSlotA4->SetAbilitySystemComponent(InOwner);
	QuickSlotB1->SetAbilitySystemComponent(InOwner);
	QuickSlotB2->SetAbilitySystemComponent(InOwner);
	QuickSlotB3->SetAbilitySystemComponent(InOwner);
	QuickSlotB4->SetAbilitySystemComponent(InOwner);
}


