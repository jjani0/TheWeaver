// Fill out our copyright notice in the Description page of Project Settings.


#include "Player/DPlayer.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/DPlayerSystemWidget.h"
#include "DLogger.h"
#include "GameplayTagContainer.h"
#include "DPlayerState.h"
#include "DAbilitySystemComponent.h"
#include "DGAAttackHitCheck.h"
#include "DGameInstance.h"
#include "DPlayerController.h"
#include "DPlayerMovementComponent.h"
#include "DStatusEffectComponent.h"
#include "InputDirection.h"
#include "DPlayerWeaponActor.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Instances/DPlayerAnimInstance.h"
#include "GAS/GA/DGACrouch.h"
#include "DWeaponActor.h"
#include "DTags.h"
#include "Inventory/ItemSlot.h"
#include "UI/DSkillQuickSlotHUD.h"
#include "SkillTree/SkillData.h"
#include "Camera/DCameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "LockOn/DLockOnComponent.h"
#include "UI/DUIManager.h"

void ADPlayer::SetWorldDilation(float Dilation)
{
	// 시간없다... 대충 기능만 되도록
	if (0 < Dilation)
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), Dilation);
		CustomTimeDilation = 1 / Dilation; 
	}
}

void ADPlayer::SetLastEquippedWeaponTypeTag(FGameplayTag NewTag)
{
	LastEquippedWeaponTypeTag = NewTag;
}

void ADPlayer::SetActorRotationInterp(float DeltaTime)
{
	if (bRotationInterp)
	{
		FRotator SmoothedRotation = FMath::RInterpTo(GetActorRotation(), TargetRotator, DeltaTime, 20);
		SetActorRotation(SmoothedRotation);

		if (SmoothedRotation.Equals(TargetRotator, 1.f))
		{
			bRotationInterp = false;
			SetActorRotation(TargetRotator);
		}
	}
}

void ADPlayer::RotationInputDirection()
{
	if (InputVector.IsNearlyZero()) return;

	// 1. 캐릭터의 컨트롤러로부터 카메라 회전값 가져오기
	const FRotator ControlRot = GetController()->GetControlRotation();
	const FRotator YawRot(0.f, ControlRot.Yaw, 0.f);

	// 2. 카메라 기준 Forward / Right
	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right   = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	// 3. 입력을 월드 방향으로 변환
	FVector WorldDir = (Forward * InputVector.X) + (Right * InputVector.Y);
	WorldDir.Z = 0.f;
	WorldDir.Normalize();

	// 4. 방향 벡터 → 회전 → Yaw 반환
	FRotator NewRot = FRotator(0.f, WorldDir.Rotation().Yaw, 0.f);

	bRotationInterp = true;
	TargetRotator = NewRot;
}

void ADPlayer::OnWeaponHit(AActor* HitActor)
{
	if (!ASC || !HitActor || HitActor == this)
	{
		return;
	}
	// [로그 추가] 어떤 액터와 부딪혔는지 이름과 클래스를 출력합니다.
	UE_LOG(LogTemp, Log, TEXT("Weapon hit a target! -> Target Name: %s, Target Class: %s"),
	       *HitActor->GetName(),
	       *HitActor->GetClass()->GetName());

	// 플레이어인지 확인하는 로직
	ADPlayer* DPlayer = Cast<ADPlayer>(HitActor);

	if (DPlayer)
	{
		// [로그 추가] 플레이어로 확인되었음을 알립니다.
		UE_LOG(LogTemp, Log, TEXT("Target confirmed as a Player. Proceeding to send GameplayEvent."));

		FGameplayEventData Payload;
		FGameplayAbilityTargetDataHandle TargetDataHandle =
			UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(HitActor);
		Payload.TargetData = TargetDataHandle;
		Payload.Instigator = this;

		ASC->HandleGameplayEvent(DTAG_EVENT_HIT_TARGET, &Payload);
	}
}

void ADPlayer::SetCanTransitionOutOfMontage(bool bCanTransition)
{
	bCanTransitionOutOfMontage = bCanTransition;
}

void ADPlayer::OnBindingTagChanged(const FGameplayTag ChangedTag, int32 NewCount)
{
	if (0 < NewCount)
	{
		// 못움직임
		DLOG(TEXT("@ # Binding # @"));
		GetCharacterMovement()->DisableMovement();
	}
	else
	{
		// 움직임
		DLOG(TEXT("Can Move!"));
		GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	}
}

void ADPlayer::ShoulderMove(const FInputActionValue& Value)
{
	InputVector = Value.Get<FVector2D>();

	// 다운된 상태인지 체크
	if (ASC && ASC->HasMatchingGameplayTag(DTAG_STATE_ISDOWNED))
	{
		// 이동 입력 확인
		if (!InputVector.IsNearlyZero())
		{
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, DTAG_ACTION_GETUPINPUT, FGameplayEventData());
		}
		return;
	}
	
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// 월드 방향으로 변환
	FVector WorldDirection = ForwardDirection * InputVector.Y + RightDirection * InputVector.X;
	// X/Y 평면에 투영해서 방향만 저장
	CachedInputDirection = FVector2D(WorldDirection.X, WorldDirection.Y).GetSafeNormal();
	LastMoveDirection = CachedInputDirection;

	AddMovementInput(ForwardDirection, InputVector.X);
	AddMovementInput(RightDirection, InputVector.Y);
}

void ADPlayer::StopMove()
{
	CachedInputDirection = FVector2D::ZeroVector;
	InputVector = FVector2D::ZeroVector;
}

void ADPlayer::ShoulderLook(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (!bLockYaw)
	{
		AddControllerYawInput(LookAxisVector.X);
	}
	AddControllerPitchInput(-LookAxisVector.Y);
}

bool ADPlayer::IsCasting() const
{
	if (ASC && ASC->HasMatchingGameplayTag(DTAG_STATE_ISCASTING))
	{
		return true;
	}
	return false;
}

void ADPlayer::BeginPlay()
{
	Super::BeginPlay();

	USkeletalMeshComponent* CharacterMesh = GetMesh();
	if (CharacterMesh)
	{
		CharacterMesh->SetRenderCustomDepth(true);
		CharacterMesh->SetCustomDepthStencilValue(1);
	}

	ADPlayerController* PC = Cast<ADPlayerController>(GetController());
	if (PC && PC->PlayerCameraManager)
	{
		PC->PlayerCameraManager->ViewPitchMin = -89.0f;
		PC->PlayerCameraManager->ViewPitchMax = 89.0f;
		
		UEnhancedInputLocalPlayerSubsystem* EnhancedInputSystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		if (EnhancedInputSystem)
		{
			EnhancedInputSystem->ClearAllMappings();
			if (PlayerIMC)
			{
				EnhancedInputSystem->AddMappingContext(PlayerIMC, 0);
			}
		}

		UDUIManager* UIManager = GetGameInstance<UDGameInstance>()->GetUIManager();
		if (UIManager)
		{
			UDMainHUD* MainHUD = UIManager->GetMainHUD();
			if (MainHUD)
			{
				MainHUD->SetVisibility(ESlateVisibility::Visible);
				MainHUD->SetAbilitySystemComponent(this);
			}
		}
	}

	if (ASC)
	{
		FGameplayTag DeathTag = DTAG_Event_Character_Die;
		ASC->RegisterGameplayTagEvent(DeathTag).AddUObject(this, &ADPlayer::OnDeathEvent);
		for (const auto& Spec : ASC->GetActivatableAbilities())
		{
			// if (Spec.Ability)
			// {
			// 	UE_LOG(LogTemp, Warning, TEXT("ASC Ability: %s, InputID: %d"), *Spec.Ability->GetName(), Spec.InputID);
			// }
		}
	}

	OnReadyEvent.Broadcast();
}

ADPlayer::ADPlayer()
	: bLockYaw(false)
{
	ASC = CreateDefaultSubobject<UDAbilitySystemComponent>(TEXT("DAbilitySystemComponent"));
	SEC = CreateDefaultSubobject<UDStatusEffectComponent>(TEXT("DStatusEffectComponent"));
	
	// Camera
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// CameraBoom->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	CameraBoom->bInheritPitch = true;
	CameraBoom->bInheritYaw = true;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bDoCollisionTest = false;

	FollowCamera = CreateDefaultSubobject<UDCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	LockOnComponent = CreateDefaultSubobject<UDLockOnComponent>(TEXT("LockOnComponent"));
	
	// bUseControllerRotationYaw = true;

	// 발차기 트레일 생성 및 비활성화
	KickTrail = CreateDefaultSubobject<UNiagaraComponent>(TEXT("KickTrail"));
	KickTrail->SetupAttachment(GetMesh());
	KickTrail->bAutoActivate = false;

	// Crouch

	// Input
	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionJumpRef(
		TEXT("/Script/EnhancedInput.InputAction'/Game/ProjectD/Input/Actions/IA_Jump.IA_Jump'"));
	if (nullptr != InputActionJumpRef.Object)
	{
		JumpAction = InputActionJumpRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionCrouchRef(
		TEXT("/Script/EnhancedInput.InputAction'/Game/ProjectD/Input/Actions/IA_Crouch.IA_Crouch'"));
	if (nullptr != InputActionCrouchRef.Object)
	{
		CrouchAction = InputActionCrouchRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionShoulderMoveRef(
		TEXT("/Script/EnhancedInput.InputAction'/Game/ProjectD/Input/Actions/IA_ShoulderMove.IA_ShoulderMove'"));
	if (nullptr != InputActionShoulderMoveRef.Object)
	{
		ShoulderMoveAction = InputActionShoulderMoveRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionShoulderLookRef(
		TEXT("/Script/EnhancedInput.InputAction'/Game/ProjectD/Input/Actions/IA_ShoulderLook.IA_ShoulderLook'"));
	if (nullptr != InputActionShoulderLookRef.Object)
	{
		ShoulderLookAction = InputActionShoulderLookRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionAttackRef(
		TEXT("/Script/EnhancedInput.InputAction'/Game/ProjectD/Input/Actions/IA_Attack.IA_Attack'"));
	if (nullptr != InputActionAttackRef.Object)
	{
		AttackAction = InputActionAttackRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionEquipUnequipRef(
		TEXT(
			"/Script/EnhancedInput.InputAction'/Game/ProjectD/Input/Actions/IA_EquipUnequipWeapon.IA_EquipUnequipWeapon'"));
	if (nullptr != InputActionEquipUnequipRef.Object) { EquipUnequipWeaponAction = InputActionEquipUnequipRef.Object; }


	GetMesh()->SetupAttachment(RootComponent);
	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));


	PlayerSystemWidget = CreateDefaultSubobject<UDPlayerSystemWidget>(TEXT("PlayerSystemWidget"));

	// 기본값 설정
	LastEquippedWeaponTypeTag = DTAG_STATE_UNEQUIPED; // 시작 시 근접 무기가 기본으로 가정
}

void ADPlayer::AutoCameraFOV(float DeltaTime)
{
	FVector Velocity = GetCharacterMovement()->Velocity;
	float GroundSpeed = Velocity.Size2D();

	if (10 < GroundSpeed)
	{
		FollowCamera->FOVDeltaEffect(GroundSpeed / 40, 10, 0);
	}
	else
	{
		FollowCamera->FOVDeltaEffect(0, 10, 10);
	}
}

void ADPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// AutoCameraFOV(DeltaTime);

	SetActorRotationInterp(DeltaTime);
}

void ADPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (ASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("[SERVER][ASC GameplayTags]: %s"), *ASC->GetOwnedGameplayTags().ToStringSimple());
	}
	if (!DPlayerState)
	{
		DPlayerState = GetPlayerState<ADPlayerState>();
	}

	if (DPlayerState && ASC)
	{
		// PlayerState가 OwnerActor로 들어가도록 수정
		ASC->InitAbilityActorInfo(this, this);
		SEC->Initialize(ASC);

		InitializeAttributesFromDataTable();

		ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP);
		ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_MELEE);
		ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_RANGED);
		ASC->AddLooseGameplayTag(DTAG_STATE_UNEQUIPED);

		ASC->RegisterGameplayTagEvent(DTAG_DEBUFF_BINDING).AddUObject(this, &ADPlayer::OnBindingTagChanged);

		for (const auto& StartAbility : StartAbilities)
		{
			if (StartAbility)
			{
				FGameplayAbilitySpec Spec(StartAbility, 1, -1, this); // Level 1, InputID -1 (no direct input)
				ASC->GiveAbility(Spec);
			}
		}
		for (const auto& StartInputAbility : StartInputAbilities)
		{
			if (StartInputAbility.Value)
			{
				FGameplayAbilitySpec StartSpec(StartInputAbility.Value, 1, static_cast<uint8>(StartInputAbility.Key),
				                               this); // Level 1, InputID 설정
				ASC->GiveAbility(StartSpec);
			}
		}

		UDGameInstance* GI = GetGameInstance<UDGameInstance>();
		if (GI)
		{
			APlayerController* PlayerController = CastChecked<APlayerController>(NewController);

			if (GI->bDebugGAS)
			{
				PlayerController->ConsoleCommand(TEXT("showdebug abilitysystem"));
			}
			if (GI->bDebugDrawCollision)
			{
				PlayerController->ConsoleCommand(TEXT("show collision"));
			}
		}
	}

	if (HasAuthority()) // 서버에서만 스폰
	{
		if (GetMeleeWeaponClass() && !MeleeWeaponInstance) // 근접 무기 클래스가 있고 아직 스폰되지 않았다면
		{
			MeleeWeaponInstance = Internal_SpawnWeapon(GetMeleeWeaponClass());
			if (MeleeWeaponInstance)
			{
				// [수정] 무기를 숨기지 않고 보이도록 부착 (true -> false)
				Internal_AttachWeaponToSocket(MeleeWeaponInstance, SheathedMeleeSocketName, false);
				UE_LOG(LogTemp, Log, TEXT("Melee weapon spawned and sheathed to back (visible)."));
			}
		}

		if (GetRangedWeaponClass() && !RangedWeaponInstance) // 원거리 무기 클래스가 있고 아직 스폰되지 않았다면
		{
			RangedWeaponInstance = Internal_SpawnWeapon(GetRangedWeaponClass());
			if (RangedWeaponInstance)
			{
				// [수정] 무기를 숨기지 않고 보이도록 부착 (true -> false)
				Internal_AttachWeaponToSocket(RangedWeaponInstance, SheathedRangedSocketName, false);
				UE_LOG(LogTemp, Log, TEXT("Ranged weapon spawned and sheathed to hip (visible)."));
			}
		}
	}

	PlayerSystemWidget->Initialize();

	GetGameInstance<UDGameInstance>()->GetUIManager()->SetAbilitySystemComponent(this);

}

void ADPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EnhancedInputComponent->BindAction(ShoulderMoveAction, ETriggerEvent::Triggered, this, &ADPlayer::ShoulderMove);
	EnhancedInputComponent->BindAction(ShoulderMoveAction, ETriggerEvent::Completed, this, &ADPlayer::StopMove);

	EnhancedInputComponent->BindAction(ShoulderLookAction, ETriggerEvent::Triggered, this, &ADPlayer::ShoulderLook);
	//EnhancedInputComponent->BindAction(QuaterMoveAction, ETriggerEvent::Triggered, this, &ADPlayer::QuaterMove);
	//EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Started, this, &ADPlayer::StartRun);
	//EnhancedInputComponent->BindAction(RunAction, ETriggerEvent::Completed, this, &ADPlayer::StopRun);
	
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ADPlayer::GASInputPressed,
	                                   static_cast<int32>(EInputActionId::Jump));
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ADPlayer::GASInputReleased,
	                                   static_cast<int32>(EInputActionId::Jump));

	EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &ADPlayer::GASInputPressed,
	                                   static_cast<int32>(EInputActionId::Attack));

	EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ADPlayer::GASInputPressed,
	                                   static_cast<int32>(EInputActionId::Sprint));
	EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ADPlayer::GASInputReleased,
	                                   static_cast<int32>(EInputActionId::Sprint));

	EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &ADPlayer::GASInputPressed,
	                                   static_cast<int32>(EInputActionId::Crouch));
	// EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &ADPlayer::GASInputPressed, static_cast<int32>(EInputActionId::Crouch));

	EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &ADPlayer::GASInputPressed,
	                                   static_cast<int32>(EInputActionId::Dodge));

	EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Started, this, &ADPlayer::GASInputPressed,
	                                   static_cast<int32>(EInputActionId::Block));
	EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Completed, this, &ADPlayer::GASInputReleased,
	                                   static_cast<int32>(EInputActionId::Block));

	EnhancedInputComponent->BindAction(LockOnToggleAction, ETriggerEvent::Started, this, &ADPlayer::LockOnToggle);

	EnhancedInputComponent->BindAction(ToggleCommandListAction, ETriggerEvent::Started, this, &ADPlayer::ToggleCommandList);
	
	EnhancedInputComponent->BindAction(EquipUnequipWeaponAction, ETriggerEvent::Started, this,
	                                   &ADPlayer::GASInputPressed, static_cast<int32>(EInputActionId::EquipUnequip));

}

void ADPlayer::GASInputPressed(int32 InputId)
{
	if (!ASC) return;

	FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromInputID(InputId);
	if (!Spec) return;

	if (Spec->IsActive())
	{
		// 어빌리티가 이미 활성 상태이면, 어빌리티 내부의 InputPressed를 호출
		ASC->AbilitySpecInputPressed(*Spec);
	}
	else
	{
		// 비활성 상태이면, 어빌리티 활성화 시도
		ASC->TryActivateAbility(Spec->Handle);
	}
}

void ADPlayer::GASInputReleased(int32 InputId)
{
	if (!ASC)
	{
		DLOG_ERROR(TEXT("[ADPlayer::GASInputReleased] ASC is null!"));
		return;
	}

	FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromInputID(InputId);
	if (Spec)
	{
		Spec->InputPressed = false;
		if (Spec->IsActive())
		{
			ASC->AbilitySpecInputReleased(*Spec);
		}
		else
		{
			// 수동으로 Cancel 호출 필요 시도
			ASC->CancelAbilityHandle(Spec->Handle);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("No Spec found for InputId %d"), InputId);
	}
}

void ADPlayer::SetLockYawCamera(bool Lock)
{
	bLockYaw = Lock;
}

bool ADPlayer::IsSprinting() const
{
	FGameplayTagContainer TagsToCheck;
	TagsToCheck.AddTag(DTAG_STATE_ISSPRINTING);

	EInputDirection Direction = GetInputDirection();

	if (ASC)
	{
		// DTAG_STATE_ISSPRINTING 태그가 들어있네?
		if (ASC->HasAnyMatchingGameplayTags(TagsToCheck) && Direction != EInputDirection::None)
		{
			return true;
		}
	}
	return false;
}

bool ADPlayer::IsBlocking() const
{
	FGameplayTagContainer TagsToCheck;
	TagsToCheck.AddTag(DTAG_STATE_ISBLOCKING);

	if (ASC)
	{
		if (ASC->HasAnyMatchingGameplayTags(TagsToCheck))
		{
			return true;
		}
	}
	return false;
}

bool ADPlayer::IsAttacking() const
{
	FGameplayTagContainer TagsToCheck;
	TagsToCheck.AddTag(DTAG_STATE_ISATTACKING);

	if (ASC)
	{
		if (ASC->HasAnyMatchingGameplayTags(TagsToCheck))
		{
			return true;
		}
	}
	return false;
}

bool ADPlayer::IsCrouching() const
{
	FGameplayTagContainer TagsToCheck;
	TagsToCheck.AddTag(DTAG_STATE_ISCROUCHING);

	if (ASC)
	{
		if (ASC->HasAnyMatchingGameplayTags(TagsToCheck))
		{
			return true;
		}
	}

	return false;
}

bool ADPlayer::IsLockOn() const
{
	if (LockOnComponent)
	{
		return LockOnComponent->IsLockOn();
	}
	return false;
}

bool ADPlayer::IsCombat() const
{
	FGameplayTagContainer TagsToCheck;
	TagsToCheck.AddTag(DTAG_STATE_EQUIP);
	if (ASC)
	{
		if (ASC->HasAnyMatchingGameplayTags(TagsToCheck))
		{
			return true;
		}
	}
	return false;
}

void ADPlayer::SetRotationLookTarget(const AActor* Target)
{
	const FVector StartLocation = GetActorLocation();
	const FVector TargetLocation = Target->GetActorLocation();
	const FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(StartLocation, TargetLocation);
	const FRotator TargetRotation(0.f, LookAtRotation.Yaw, 0.f);
	
	SetActorRotation(TargetRotation);
}

void ADPlayer::LockOnToggle()
{
	if (LockOnComponent)
	{
		LockOnComponent->ToggleLockOn();
	}
	else
	{
		DLOG(TEXT("ADPlayer::LockOnToggle LockOnComponent is nullptr"));
	}
}

void ADPlayer::ToggleCommandList()
{
	DLOG(TEXT("ADPlayer::ToggleCommandList"));
	GetGameInstance<UDGameInstance>()->GetUIManager()->GetMainHUD()->ToggleCommandList();
}
bool ADPlayer::CanDodge() const
{
	FGameplayTagContainer TagsToCheck;
	TagsToCheck.AddTag(DTAG_ACTION_DODGE);

	if (ASC)
	{
		if (ASC->HasAnyMatchingGameplayTags(TagsToCheck))
		{
			return true;
		}
	}

	return false;
}

EInputDirection ADPlayer::GetInputDirection() const
{
	if (IsLockOn())
	{
		return GetInputDirectionRelative(CachedInputDirection, this);
	}

	return EInputDirection::Forward;
	
}

void ADPlayer::AddSoulStone(FGameplayTag InElementType, int32 Amount)
{
	if (DPlayerState)
	{
		DPlayerState->AddSoulStone(InElementType, Amount);
		UDUIManager* UIManager = GetGameInstance<UDGameInstance>()->GetUIManager();
		UIManager->ShowToast(InElementType.GetTagName(), Amount);
	}
}

int32 ADPlayer::GetSoulStoneCount(FGameplayTag InElementType) const
{
	if (DPlayerState)
	{
		return DPlayerState->GetSoulStoneCount(InElementType);
	}
	return -1;
}

bool ADPlayer::IsHaveSoulStone(FGameplayTag InElementType, int Amount) const
{
	if (DPlayerState)
	{
		return DPlayerState->IsHaveSoulStone(InElementType, Amount);
	}
	return false;
}

bool ADPlayer::UseSoulStone(FGameplayTag InElementType, int Amount)
{
	if (DPlayerState)
	{
		return DPlayerState->UseSoulStone(InElementType, Amount);
	}
	return false;
}

void ADPlayer::ChangePlayerIMC()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSystem = ULocalPlayer::GetSubsystem<
		UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
	if (EnhancedInputSystem)
	{
		EnhancedInputSystem->ClearAllMappings();
		UE_LOG(LogTemp, Warning, TEXT("[PLAYER] ClearAllMappings called!"));
		if (PlayerIMC)
		{
			EnhancedInputSystem->AddMappingContext(PlayerIMC, 0);
			UE_LOG(LogTemp, Warning, TEXT("[PLAYER] PlayerIMC 등록!"));
		}
	}
}

void ADPlayer::ChangeCutsceneIMC()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSystem = ULocalPlayer::GetSubsystem<
		UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
	if (EnhancedInputSystem)
	{
		EnhancedInputSystem->ClearAllMappings();
		UE_LOG(LogTemp, Warning, TEXT("[CUTSCENE] ClearAllMappings called!"));
		if (CutsceneIMC)
		{
			
			EnhancedInputSystem->AddMappingContext(CutsceneIMC, 1);
			UE_LOG(LogTemp, Warning, TEXT("[CUTSCENE] CutsceneIMC 등록!"));
		}
	}
}

void ADPlayer::EnableWeaponCollision_Implementation(FName SocketName)
{
}

void ADPlayer::DisableWeaponCollision_Implementation(FName SocketName)
{
}

void ADPlayer::EnableWeaponCollision_Internal(FName SocketName)
{
}

void ADPlayer::DisableWeaponCollision_Internal(FName SocketName)
{
}

void ADPlayer::StartAttackTrace_Implementation()
{
}

void ADPlayer::StopAttackTrace_Implementation()
{
}

bool ADPlayer::TryActiveSkillByID(int32 SkillID)
{
	if (!ASC)
	{
		DLOG(TEXT("ADPlayer::TryActiveSkillByID ASC is nullptr"));
		return false;
	}

	// 그냥 함 꺼내봤다
	FSkillData SkillData;
	if (GetGameInstance<UDGameInstance>()->GetSkillData(SkillID, SkillData))
	{
		DLOGF(TEXT("ADPlayer::TryActiveSkillByID - %d"), SkillID);

		GASInputPressed(SkillID);

		return true;
	}

	return false;
}

void ADPlayer::Internal_AttachWeaponToSocket(ADPlayerWeaponActor* WeaponToAttach, FName SocketName,
                                             bool bIsHiddenCustom)
{
	if (IsValid(WeaponToAttach) && IsValid(GetMesh()))
	{
		WeaponToAttach->AttachToComponent(
			GetMesh(),
			FAttachmentTransformRules::KeepRelativeTransform,
			SocketName
		);
		// 무기 보이게 설정
		WeaponToAttach->SetActorHiddenInGame(bIsHiddenCustom);
	}
}

void ADPlayer::OnWeaponUnEquipped_Implementation()
{
	ADPlayerWeaponActor* WeaponToSheathe = CurrentWeaponRight;
	if (IsValid(WeaponToSheathe))
	{
		if (WeaponToSheathe == MeleeWeaponInstance)
		{
			Internal_AttachWeaponToSocket(MeleeWeaponInstance, SheathedMeleeSocketName, false);
		}
		else if (WeaponToSheathe == RangedWeaponInstance)
		{
			Internal_AttachWeaponToSocket(RangedWeaponInstance, SheathedRangedSocketName, false);
		}

		/*if (WeaponToSheathe->DistortionTrailComponent)
		{
			WeaponToSheathe->DistortionTrailComponent->Deactivate();
		}*/

		if (ASC)
		{
			ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_MELEE);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_RANGED);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP);
			ASC->AddLooseGameplayTag(DTAG_STATE_UNEQUIPED);
		}

		CurrentWeaponRight = nullptr;
	}
}

void ADPlayer::OnWeaponEquipped_Implementation()
{
	FGameplayTag WeaponTagToEquip = GetLastEquippedWeaponTypeTag();
	ADPlayerWeaponActor* WeaponToEquip = nullptr;
	FName TargetSocket = NAME_None;

	if (WeaponTagToEquip == DTAG_STATE_EQUIP_MELEE)
	{
		WeaponToEquip = MeleeWeaponInstance;
		TargetSocket = RightHandWeaponSocketName;
	}
	else if (WeaponTagToEquip == DTAG_STATE_EQUIP_RANGED)
	{
		WeaponToEquip = RangedWeaponInstance;
		TargetSocket = RangedWeaponSocketName;
	}

	if (IsValid(WeaponToEquip))
	{
		Internal_AttachWeaponToSocket(WeaponToEquip, TargetSocket, false);
		CurrentWeaponRight = WeaponToEquip;

		/*if (CurrentWeaponRight->DistortionTrailComponent)
		{
			CurrentWeaponRight->DistortionTrailComponent->Activate(true);
		}*/

		if (ASC)
		{
			ASC->RemoveLooseGameplayTag(DTAG_STATE_UNEQUIPED);
			ASC->AddLooseGameplayTag(WeaponTagToEquip);
			ASC->AddLooseGameplayTag(DTAG_STATE_EQUIP);
		}
	}
}

ADPlayerWeaponActor* ADPlayer::Internal_SpawnWeapon(TSubclassOf<ADPlayerWeaponActor> WeaponClass)
{
	if (!GetWorld() || !WeaponClass || !GetMesh()) return nullptr;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ADPlayerWeaponActor* NewWeapon = GetWorld()->SpawnActor<ADPlayerWeaponActor>(
		WeaponClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	if (NewWeapon)
	{
		NewWeapon->OnWeaponHitTarget.BindUObject(this, &ADPlayer::OnWeaponHit); // 이벤트 바인딩
	}
	return NewWeapon;
}

void ADPlayer::Internal_DestroyAllWeaponActors()
{
	if (IsValid(MeleeWeaponInstance))
	{
		MeleeWeaponInstance->SetActorHiddenInGame(false); // 보이도록 설정
		//MeleeWeaponInstance->DWeaponDisableCollisionBox();
		Internal_AttachWeaponToSocket(MeleeWeaponInstance, SheathedMeleeSocketName, false); // 수납 소켓으로 이동 (보이게)
	}
	if (IsValid(RangedWeaponInstance))
	{
		RangedWeaponInstance->SetActorHiddenInGame(false); // 보이도록 설정
		//RangedWeaponInstance->DWeaponDisableCollisionBox();
		Internal_AttachWeaponToSocket(RangedWeaponInstance, SheathedRangedSocketName, false); // 수납 소켓으로 이동 (보이게)
	}


	CurrentWeaponRight = nullptr;
	CurrentWeaponLeft = nullptr;
	CurrentSheathedWeapon = nullptr;


	UE_LOG(LogTemp, Log, TEXT("All weapon actors destroyed."));
}

void ADPlayer::Internal_EquipWeaponType(FGameplayTag WeaponTypeTag)
{
	// 현재 손에 들려있는 무기가 있다면, 이를 수납 소켓으로 옮기고 숨기지 않습니다.
	if (IsValid(CurrentWeaponRight))
	{
		if (CurrentWeaponRight == MeleeWeaponInstance)
		{
			Internal_AttachWeaponToSocket(MeleeWeaponInstance, SheathedMeleeSocketName, false); // 보이게 수납
		}
		else if (CurrentWeaponRight == RangedWeaponInstance)
		{
			Internal_AttachWeaponToSocket(RangedWeaponInstance, SheathedRangedSocketName, false); // 보이게 수납
		}
		//CurrentWeaponRight->DWeaponDisableCollisionBox(); // 수납된 무기 콜리전 비활성화
	}
	CurrentWeaponLeft = nullptr;
	CurrentSheathedWeapon = nullptr; // 다른 무기 포인터도 정리

	// 새로 장착할 무기 인스턴스를 찾고, 이 인스턴스를 CurrentWeaponRight에 할당합니다.
	// 하지만 여기서 무기를 손 소켓으로 "이동"시키지 않습니다. 그건 AnimNotify 역할입니다.
	ADPlayerWeaponActor* WeaponInstanceToEquip = nullptr;
	FName TargetEquipSocket = NAME_None; // 이 소켓은 OnWeaponEquipped_Implementation에서 사용될 것입니다.
	FGameplayTag NewEquipStateTag;

	if (WeaponTypeTag == DTAG_STATE_EQUIP_MELEE && IsValid(MeleeWeaponInstance))
	{
		WeaponInstanceToEquip = MeleeWeaponInstance;
		TargetEquipSocket = RightHandWeaponSocketName; // 소켓 이름 저장
		NewEquipStateTag = DTAG_STATE_EQUIP_MELEE;
	}
	else if (WeaponTypeTag == DTAG_STATE_EQUIP_RANGED && IsValid(RangedWeaponInstance))
	{
		WeaponInstanceToEquip = RangedWeaponInstance;
		TargetEquipSocket = RangedWeaponSocketName; // 소켓 이름 저장
		NewEquipStateTag = DTAG_STATE_EQUIP_RANGED;
	}

	// 유효한 무기 인스턴스를 찾았다면,
	if (WeaponInstanceToEquip)
	{
		// 무기를 손 소켓에 부착하지 않습니다! (그것은 AnimNotify 역할입니다.)
		// 다만, 무기가 이미 수납 소켓에 부착되어 있다면 숨기지 않도록 합니다.
		WeaponInstanceToEquip->SetActorHiddenInGame(false); // 보장 (현재 수납 소켓에 있다면)

		CurrentWeaponRight = WeaponInstanceToEquip; // 현재 활성화될 무기로 설정 (이 포인터가 손에 들릴 무기)

		if (ASC)
		{
			ASC->RemoveLooseGameplayTag(DTAG_STATE_UNEQUIPED);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_MELEE);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_RANGED);
			ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP);

			ASC->AddLooseGameplayTag(NewEquipStateTag);
			ASC->AddLooseGameplayTag(DTAG_STATE_EQUIP);
		}
		// LastEquippedWeaponTypeTag = NewEquipStateTag;
	}
	else // 장착할 무기 인스턴스를 찾지 못했을 때
	{
		// ... (실패 처리 로직은 이전과 동일) ...
		CurrentWeaponRight = nullptr; // 장착 실패 시 포인터 초기화
		CurrentWeaponLeft = nullptr;
		CurrentSheathedWeapon = nullptr;
	}
}

void ADPlayer::Internal_SheatheCurrentWeapon()
{
	// 무기를 손에서 등으로 즉시 옮기지 않습니다.
	// 대신, 애니메이션이 끝날 때까지 무기가 손에 보이도록 포인터를 유지합니다.

	if (IsValid(CurrentWeaponRight))
	{
		//CurrentWeaponRight->DWeaponDisableCollisionBox(); // 콜리전만 먼저 비활성화
		// CurrentWeaponRight->SetActorHiddenInGame(false); // 가시성은 이미 true이므로 추가할 필요 없음
	}

	// GameplayTag 업데이트: 현재 장착된 무기 태그를 제거하고 미장착 태그를 추가합니다.
	// 이 태그 변경은 애니메이션 시작과 함께 이루어져도 괜찮습니다.
	if (ASC)
	{
		ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_MELEE);
		ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP_RANGED);
		ASC->RemoveLooseGameplayTag(DTAG_STATE_EQUIP);
		ASC->AddLooseGameplayTag(DTAG_STATE_UNEQUIPED);
	}
}

FGameplayTag ADPlayer::GetCurrentEquippedWeaponType() const
{
	if (ASC && ASC->HasMatchingGameplayTag(DTAG_STATE_EQUIP_MELEE))
	{
		return DTAG_STATE_EQUIP_MELEE;
	}
	if (ASC && ASC->HasMatchingGameplayTag(DTAG_STATE_EQUIP_RANGED))
	{
		return DTAG_STATE_EQUIP_RANGED;
	}
	return DTAG_STATE_UNEQUIPED;
}

bool ADPlayer::IsUnequipped() const
{
	return ASC && ASC->HasMatchingGameplayTag(DTAG_STATE_UNEQUIPED);
}

void ADPlayer::SetDead()
{
	Super::SetDead();
	UE_LOG(LogTemp, Warning, TEXT("SetDead called!"));
	if (UDPlayerAnimInstance* DAnim = Cast<UDPlayerAnimInstance>(GetMesh()->GetAnimInstance()))
	{
		DAnim->SetIsDead(true);
	}
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->SetIgnoreLookInput(true);
		PC->SetIgnoreMoveInput(true);
	}
}

void ADPlayer::OnDeathEvent(const FGameplayTag Tag, int32 NewCount)
{
	UE_LOG(LogTemp, Warning, TEXT("OnDeathEvent called! Tag: %s, NewCount: %d"), *Tag.ToString(), NewCount);
	if (0 < NewCount)
	{
		SetDead();

		// for respawn UI
		OnPlayerDead.Broadcast();
	}
}

UDPlayerSystemWidget* ADPlayer::GetPlayerSystemWidget() const
{
	return PlayerSystemWidget;
}

bool ADPlayer::IsDowned() const
{
	return ASC->HasMatchingGameplayTag(DTAG_STATE_ISDOWNED);
}
