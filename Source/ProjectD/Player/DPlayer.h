// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "InputActionId.h"
#include "CoreMinimal.h"
#include "DCharacter.h"
#include "InputACtionValue.h"
#include "InputDirection.h"
#include "Common/InputActionId.h"
#include "Player/DPlayerWeaponActor.h"
#include "Interfaces/DCombatInterface.h"
#include "DPlayer.generated.h"

class UDCameraComponent;
class UDLockOnComponent;
class UDPlayerSystemWidget;
class ADGASPlayerState;
class ADPlayerState;
class UInputMappingContext;
class UInputAction;

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerReady);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDead);

UCLASS()
class PROJECTD_API ADPlayer : public ADCharacter, public IDCombatInterface
{
	GENERATED_BODY()

	// Property
	UPROPERTY()
	TObjectPtr<ADPlayerState> DPlayerState;
	
	FVector2D CachedInputDirection;
	FVector2D LastMoveDirection;
	FVector2D InputVector;
	
	FRotator TargetRotator;
	bool bRotationInterp;

protected:
	bool bIsRunning = false;
	bool bLockYaw;

	// Camera
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UDCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = LockOn, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UDLockOnComponent> LockOnComponent;
	
	// Player Basic Input Mapping Context
	UPROPERTY(EditDefaultsOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> PlayerIMC;

	// Input Mapping Context For Cutscene
	UPROPERTY(EditDefaultsOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> CutsceneIMC;

	// Cutscene Skip
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> CutsceneSkip;
	
	// Input Section
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ShoulderMoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ShoulderLookAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> SprintAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> BlockAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LockOnToggleAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ToggleCommandListAction;
	
	// GAS
	UPROPERTY(EditAnywhere, Category = GAS)
	TArray<TSubclassOf<UGameplayAbility>> StartAbilities;
	
	UPROPERTY(EditAnywhere, Category = GAS)
	TMap<EInputActionId, TSubclassOf<class UGameplayAbility>> StartInputAbilities;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	TObjectPtr<UAnimMontage> ComboActionMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Attack, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UDComboActionData> ComboActionData;

	// 플레이어가 실제로 보유하고 있는 무기 클래스들
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	TSubclassOf<ADPlayerWeaponActor> MeleeWeaponClass; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	TSubclassOf<ADPlayerWeaponActor> RangedWeaponClass; 

	// 무기 관련
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	FName RightHandWeaponSocketName = TEXT("Weapon_Actor_RSocket"); 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	FName LeftHandWeaponSocketName = TEXT("Weapon_SheathedSocket"); 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	FName RangedWeaponSocketName = TEXT("Weapon_RangedSocket");
	
	// 무기 장착/해제 인풋 액션
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> EquipUnequipWeaponAction;
	
// public:
// 	// 장착 애니메이션 몽타주 (여러 GA에서 공유)
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
// 	TObjectPtr<UAnimMontage> EquipMontage;
//
// 	// 무기 스왑
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
// 	TObjectPtr<UAnimMontage> SwapMontage;
//
protected:
	// 플레이어가 어떤 타입 무기를 들고 있는지(데이터용)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon|LastUsed")
	FGameplayTag LastEquippedWeaponTypeTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDPlayerSystemWidget* PlayerSystemWidget;
	
public:
	UDPlayerSystemWidget* GetPlayerSystemWidget() const;
	bool IsDowned() const;

	UPROPERTY()
	ADPlayerWeaponActor* EquipedMeleeWeapon;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<ADPlayerWeaponActor> CurrentWeaponLeft;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<ADPlayerWeaponActor> CurrentWeaponRight;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<ADPlayerWeaponActor> CurrentSheathedWeapon;

	// 무기 소켓 이름을 반환
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FName GetRightHandWeaponSocketName() const { return RightHandWeaponSocketName; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FName GetLeftHandWeaponSocketName() const { return LeftHandWeaponSocketName; } // 사용한다면

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FName GetRangedWeaponSocketName() const { return RangedWeaponSocketName; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetWorldDilation(float Dilation);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combo|Attack")
	float LastComboDamageMultiplier;

	// 미리 스폰되어 부착될 무기 액터 인스턴스
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon|Instances")
	TObjectPtr<ADPlayerWeaponActor> MeleeWeaponInstance;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon|Instances")
	TObjectPtr<ADPlayerWeaponActor> RangedWeaponInstance;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Effect")
	TObjectPtr<UNiagaraComponent> KickTrail;

	// 무기 스폰 및 초기 부착 소켓 이름 (새로 정의)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	FName SheathedMeleeSocketName = TEXT("Weapon_BackSocket");
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Weapon)
	FName SheathedRangedSocketName = TEXT("Weapon_HipSocket");
	
	UFUNCTION(BlueprintCallable, Category = "Weapon") // 블루프린트에서도 호출 가능하도록
	void SetLastEquippedWeaponTypeTag(FGameplayTag NewTag);

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentComboIndex = 0;

	int32 GetCurrentComboIndex() const { return CurrentComboIndex; }

	const FVector2D& GetCurrentInputDirection() const { return CachedInputDirection;}
	const FVector2D& GetLastMoveDirection() const {return LastMoveDirection; }
	const FVector2D& GetInputVector() const {return InputVector; }

	void SetActorRotationInterp(float DeltaTime);
	void RotationInputDirection();
	
	UFUNCTION()
	void OnWeaponHit(AActor* HitActor);

	FGameplayTag GetLastEquippedWeaponTypeTag() const { return LastEquippedWeaponTypeTag; }
	
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	TSubclassOf<class ADPlayerWeaponActor> GetMeleeWeaponClass() const { return MeleeWeaponClass; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	TSubclassOf<class ADPlayerWeaponActor> GetRangedWeaponClass() const { return RangedWeaponClass; }

	// 몽타주 재생 도중 움직임 전환 가능?
	bool bCanTransitionOutOfMontage = false;

	UFUNCTION(BlueprintCallable, Category = "Animation")
	void SetCanTransitionOutOfMontage(bool bCanTransition);

	// 콤보 공격 입력 중?
	bool bIsComboAttacking = false;
	void SetIsComboAttacking(bool bIsAttacking) {bIsComboAttacking = bIsAttacking;};

	// 맵핑 콘텍스트 전환을 위한 IMC 게터 함수
	TObjectPtr<class UInputMappingContext> GetPlayerIMC(){return PlayerIMC;}
	TObjectPtr<class UInputMappingContext> GetCutsceneIMC(){return CutsceneIMC;}
	
// Method
protected:
	void OnBindingTagChanged(const FGameplayTag ChangedTag, int32 NewCount);

	void ShoulderMove(const FInputActionValue& Value);
	void StopMove();
	void ShoulderLook(const FInputActionValue& Value);

	bool IsCasting() const;
	
	virtual void BeginPlay() override;
	
public:
	
	ADPlayer();
	void AutoCameraFOV(float DeltaTime);
	virtual void Tick(float DeltaTime) override;
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	FORCEINLINE UDCameraComponent* GetCameraComponent() {return FollowCamera;};
	
	UFUNCTION(BlueprintCallable, Category = "GAS")
	void GASInputPressed(int32 InputId);

	UFUNCTION(BlueprintCallable, Category = "GAS")
	void GASInputReleased(int32 InputId);
	
	UFUNCTION()
	void SetLockYawCamera(bool Lock);
	
	bool IsSprinting() const;
	bool IsBlocking() const;
	bool IsAttacking() const;
	bool IsCrouching() const;
	bool IsLockOn() const;
	bool IsCombat() const;

	UFUNCTION(BlueprintCallable)
	void SetRotationLookTarget(const AActor* Target);
	
	UFUNCTION(BlueprintCallable)
	void LockOnToggle();
	UFUNCTION(BlueprintCallable)
	void ToggleCommandList();

	UFUNCTION(blueprintCallable)
	bool CanDodge() const;
	
	UFUNCTION(BlueprintCallable)
	EInputDirection GetInputDirection() const;
	
	FORCEINLINE virtual class UAnimMontage* GetComboActionMontage() const { return ComboActionMontage; }
	FORCEINLINE class UDComboActionData* GetComboActionData() const { return ComboActionData; }

	/*
	 * 영혼석 관련 래핑함수들
	 */
	void AddSoulStone(FGameplayTag InElementType, int32 Amount);
	int32 GetSoulStoneCount(FGameplayTag InElementType) const;
	bool IsHaveSoulStone(FGameplayTag InElementType, int Amount) const;
	bool UseSoulStone(FGameplayTag InElementType, int Amount);

	// 컷씬 관련 기능
	//UFUNCTION(BlueprintCallable)
	void ChangePlayerIMC();

	//UFUNCTION(BlueprintCallable)
	void ChangeCutsceneIMC();

	// skill quick slot
	
	// 인터페이스 오버라이드
	virtual void EnableWeaponCollision_Implementation(FName SocketName) override;
	virtual void DisableWeaponCollision_Implementation(FName SocketName) override;

	// 내부 직접 호출용
	void EnableWeaponCollision_Internal(FName SocketName);
	void DisableWeaponCollision_Internal(FName SocketName);

	virtual void StartAttackTrace_Implementation() override;
	virtual void StopAttackTrace_Implementation() override;
	
	/**
	 *	스킬 사용 함수
	 *	스킬 사용이 성공하면 true, 실패하면 false 반환.
	 */
	UFUNCTION(BlueprintCallable, Category = Skill)
	bool TryActiveSkillByID(int32 SkillID);

	// ===== 무기 장착/해제/스왑 관련 새 핵심 함수들 (GA가 호출) =====

	// 무기 액터를 특정 소켓에 부착
	void Internal_AttachWeaponToSocket(ADPlayerWeaponActor* WeaponToAttach, FName SocketName, bool bIsHiddenCustom);

	virtual void OnWeaponUnEquipped_Implementation() override;
	virtual void OnWeaponEquipped_Implementation() override;

	// 무기 액터를 스폰
	ADPlayerWeaponActor* Internal_SpawnWeapon(TSubclassOf<ADPlayerWeaponActor> WeaponClass);

	// 모든 무기 액터 파괴
	void Internal_DestroyAllWeaponActors();

	// 특정 무기 타입을 장착하는 핵심 로직 (GA가 호출)
	void Internal_EquipWeaponType(FGameplayTag WeaponTypeTag); 

	// 현재 들고 있는 무기를 수납 소켓으로 이동시키고 숨기는 핵심 로직 (GA가 호출)
	void Internal_SheatheCurrentWeapon();

	// 현재 플레이어가 어떤 무기를 장착하고 있는지 타입 태그를 반환
	FGameplayTag GetCurrentEquippedWeaponType() const;

	// 현재 플레이어가 어떤 무기 타입도 장착하고 있지 않은지 확인
	bool IsUnequipped() const;

	// 죽음
	float DeadEventDelayTime = 5.0f;
	virtual void SetDead() override;
	void OnDeathEvent(const FGameplayTag Tag, int32 NewCount);

	UPROPERTY(BlueprintAssignable)
	FOnPlayerReady OnReadyEvent;

	UPROPERTY()
	FOnPlayerDead OnPlayerDead;
	
	// 컷신 관련
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cutscene")
	bool bAutoRunning;

};

