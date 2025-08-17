// DAnimNotifyAttackHitCheckEnd.cpp
#include "AnimNotifies/DAnimNotifyAttackHitCheckEnd.h"
#include "DPlayer.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "DGAAttackHitCheck.h"
#include "ProjectD/Interfaces/DCombatInterface.h"

void UDAnimNotifyAttackHitCheckEnd::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	// UE_LOG(LogTemp, Error, TEXT("<<<<< DAnimNotifyAttackHitCheckEnd IS FIRING! >>>>>"));

	Super::Notify(MeshComp, Animation, EventReference); 

	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) return;

	// 인터페이스 호출 부분은 더 이상 필요 없으므로 제거하거나 주석 처리합니다.
	// if (IDCombatInterface* CombatInterface = Cast<IDCombatInterface>(Owner)) ...

	if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Owner))
	{
		FGameplayTagContainer TagsToCancel;
		TagsToCancel.AddTag(DTAG_ACTION_ATTACKHITCHECK);

		ASC->CancelAbilities(&TagsToCancel);

		// UE_LOG(LogTemp, Log, TEXT("[AnimNotify] CancelAbilities called with tag: Ability.Attack.HitCheck"));
	}
}