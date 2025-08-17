// Fill out your copyright notice in the Description page of Project Settings.

#include "CutScene/DCutSceneManager.h"

#include "CineCameraActor.h"
#include "DGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "LevelSequencePlayer.h"
#include "LevelSequenceActor.h"
#include "MovieSceneObjectBindingID.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Instances/DPlayerAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/DPlayerSystemWidget.h"
#include "Player/DPlayer.h"
#include "Interfaces/DCutSceneEvent.h"
#include "DCutsceneHUDWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"


// Sets default values
ADCutSceneManager::ADCutSceneManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	CurrentStepIndex = 0;
	bIsPlayingCutscene = false;
	bWasUIVisible = true;
    CurrentSequencePlayer = nullptr;

    MediaSound = CreateDefaultSubobject<UMediaSoundComponent>(TEXT("MediaSound"));
    MediaSound->SetupAttachment(RootComponent);
    

}

// Called when the game starts or when spawned
void ADCutSceneManager::BeginPlay()
{
	Super::BeginPlay();

	CachedPlayerController = UGameplayStatics::GetPlayerController(this, 0);
	CachedPlayerCharacter = UGameplayStatics::GetPlayerCharacter(this, 0);
	//OriginalViewTarget = CachedPlayerController->GetViewTarget();
    CutsceneHUD = CreateWidget<UDCutsceneHUDWidget>(GetWorld(), CutsceneHUDClass);
    if (!CutsceneHUD) return;
    //CutsceneHUD->AddToViewport(100);

    if (MediaPlayer)
    {
        if (!MediaPlayer->OnEndReached.IsAlreadyBound(this, &ADCutSceneManager::HandleMediaEnd))
        {
            MediaPlayer->OnEndReached.AddDynamic(this, &ADCutSceneManager::HandleMediaEnd);
        }

        if (!MediaPlayer->OnMediaOpenFailed.IsAlreadyBound(this, &ADCutSceneManager::HandleMediaFailed))
        {
            MediaPlayer->OnMediaOpenFailed.AddDynamic(this, &ADCutSceneManager::HandleMediaFailed);
        }

        if (!MediaPlayer->OnMediaOpened.IsAlreadyBound(this, &ADCutSceneManager::HandleMediaOpened))
        {
            MediaPlayer->OnMediaOpened.AddDynamic(this, &ADCutSceneManager::HandleMediaOpened);
        }

        if (MediaSound)
        {
            MediaSound->SetMediaPlayer(MediaPlayer);
        }
    }

    // CachedPlayerController = GetWorld()->GetFirstPlayerController();
    // CachedPlayerCharacter = CachedPlayerController ? Cast<ACharacter>(CachedPlayerController->GetPawn()) : nullptr;
	
}

// Called every frame
// void ADCutSceneManager::Tick(float DeltaTime)
// {
// 	Super::Tick(DeltaTime);
//
// }

void ADCutSceneManager::HandleMediaOpened(FString OpenedUrl)
{
    UE_LOG(LogTemp, Log, TEXT("Media Opened: %s"), *OpenedUrl);
}

void ADCutSceneManager::HandleMediaFailed(FString FailedUrl)
{
    UE_LOG(LogTemp, Error, TEXT("Media Open Failed: %s"), *FailedUrl);
}



void ADCutSceneManager::HandleSequenceFinished()
{
    const FCutsceneStep& Step = CutsceneSteps[CurrentStepIndex];
    if (Step.bAutoProceed)
    {
        UE_LOG(LogTemp, Error, TEXT("Current Step Index: %d"), CurrentStepIndex);
        ProceedToNextStep();
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("Sequence finished. Waiting for manual proceed."));
    }
}

void ADCutSceneManager::SkipCutscene()
{
    if (!bIsPlayingCutscene)
    {
        UE_LOG(LogTemp, Warning, TEXT("Cutscene is not playing. Cannot skip."));
        return;
    }

    const int32 LastIndex = CutsceneSteps.Num() - 1;
    if (LastIndex < 0) return;
    
    if (CutsceneSteps.IsValidIndex(LastIndex))
    {
        CleanPrimaryCutscene();

        bIsPlayingCutscene = true; // 강제로 true 설정
        UE_LOG(LogTemp, Warning, TEXT("Cutscene skipped to last step."));
        PlayStep(LastIndex);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Invalid last step index while skipping cutscene."));
    }
}

void ADCutSceneManager::CleanPrimaryCutscene()
{
    if (CurrentSequencePlayer)
    {
        CurrentSequencePlayer->Stop();
        CurrentSequencePlayer = nullptr;
    }
    
    if (MediaPlayer && MediaPlayer->IsPlaying())
    {
        MediaPlayer->Pause();
        MediaPlayer->Close();
        
    }

    if (MediaSound)
    {
        MediaSound->SetMediaPlayer(nullptr); // 오디오 연결 끊기
    }
    
    if (CutsceneMediaWidget)
    {
        CutsceneMediaWidget->RemoveFromParent();
        CutsceneMediaWidget = nullptr;
    }
}


void ADCutSceneManager::PlayCutscene()
{
    if (CutsceneSteps.Num() == 0) return;
    bIsPlayingCutscene = true;
    if (CachedPlayerController && CutsceneHUD)
    {
        CutsceneHUD->AddToViewport(100);
        CutsceneHUD->OnFadeOutFinished.AddDynamic(this, &ADCutSceneManager::OnFadeOutFinished_Handler);
        CutsceneHUD->OnFadeInFinished.AddDynamic(this, &ADCutSceneManager::OnFadeInFinished_Handler);
        CutsceneHUD->OnLetterboxOut.AddDynamic(this, &ADCutSceneManager::OnLetterboxOut_Handler);

        GetWorld()->GetTimerManager().SetTimer(
    UIRevealTimer,
    [this]() { if (CutsceneHUD) CutsceneHUD->ShowSkipInfo(); },
    5.0f, false);
        
        FInputModeUIOnly Mode;
        Mode.SetWidgetToFocus(CutsceneHUD->TakeWidget()); // 포커스 대상
        Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock); // 취향
        CachedPlayerController->SetInputMode(Mode);
        //CachedPlayerController->bShowMouseCursor = false;

        // 또는 특정 위젯에 포커스 주기:
        CutsceneHUD->SetFocus();
    }

    PlayStep(0);
}



void ADCutSceneManager::PlayStep(int32 StepIndex)
{
    UE_LOG(LogTemp, Warning, TEXT("PlayStep(%d) called"), StepIndex);

    if (!CutsceneSteps.IsValidIndex(StepIndex)) return;

    CurrentStepIndex = StepIndex;
    const FCutsceneStep& Step = CutsceneSteps[StepIndex];
    ADPlayer* Player = Cast<ADPlayer>(CachedPlayerCharacter);
    if (bIsPlayingCutscene == false)
    {
        bIsPlayingCutscene = true;
    }

    // 입력 차단
    // if (Step.bBlockInput && CachedPlayerController)
    // {
    //     //CachedPlayerController->SetCinematicMode(true, true, true);
    //     //CachedPlayerController->SetIgnoreMoveInput(true);
    //     //CachedPlayerController->SetIgnoreLookInput(true);
    //     //DisableInput(CachedPlayerController);
    // }

    //UI 숨김
    if (Step.bHideUI)
    {
        // 실제 UI 참조 구조에 따라 달라질 수 있음 (예시용)
        GetGameInstance<UDGameInstance>()->GetUIManager()->SetVisibleMainHUD(false);
        if (Player)
            Player->GetPlayerSystemWidget()->SetVisible(false);
        
        bWasUIVisible = true;
    }

    
    if (Step.bPlayerCharacterAutoMove)
    {
        if (!Player->bAutoRunning)
        Player->bAutoRunning = true;
    }
    else
    {
        if (Player->bAutoRunning)
        Player->bAutoRunning = false;
    }

    // 카메라 전환
    // if (Step.CutsceneCamera && CachedPlayerController)
    // {
    //     //FViewTargetTransitionParams Blend;
    //     //Blend.BlendTime = 0.5f;
    //     
    //     //CachedPlayerController->SetViewTarget(Step.CutsceneCamera, Blend);
    // }

    switch (Step.StepType)
    {
        case ECutsceneStepType::Media:

        if (MediaWidgetClass)
        {
            CutsceneMediaWidget = CreateWidget<UUserWidget>(GetWorld(), MediaWidgetClass);
            if (CutsceneMediaWidget)
            {
                CutsceneMediaWidget->AddToViewport(99);

                // MediaImage라는 이름으로 된 위젯 가져오기
                UImage* MediaImage = Cast<UImage>(CutsceneMediaWidget->GetWidgetFromName(TEXT("MediaImage")));
                if (MediaImage && MediaTexture)
                {
                    FSlateBrush Brush;
                    Brush.SetResourceObject(MediaTexture);
                    MediaImage->SetBrush(Brush);

                    UE_LOG(LogTemp, Log, TEXT("MediaTexture successfully assigned to MediaImage."));
                }
                else
                {
                    UE_LOG(LogTemp, Warning, TEXT("MediaImage or MediaTexture is invalid."));
                }
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("Failed to create CutsceneMediaWidget."));
            }
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("MediaWidgetClass is not set."));
        }


        if (MediaPlayer && Step.MediaSource)
        {
            const bool bOpened = MediaPlayer->OpenSource(Step.MediaSource);
            if (bOpened)
            {
                if (Player)
                    Player->ChangeCutsceneIMC();
                UE_LOG(LogTemp, Log, TEXT("Media source opened successfully."));
                MediaPlayer->Play();
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Failed to open media source."));
            }
        }
        else
        {
            if (!MediaPlayer)
            {
                UE_LOG(LogTemp, Warning, TEXT("Media player not found"));
            }
            if (!Step.MediaSource)
            {
                UE_LOG(LogTemp, Warning, TEXT("Media source not found"));
            }
        }
            break;

        case ECutsceneStepType::Sequence:
        if (Step.SequenceAsset)
        {
            FMovieSceneSequencePlaybackSettings Settings;
            ALevelSequenceActor* OutActor;
            if (!CurrentSequencePlayer)
            {
                CurrentSequencePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
                   GetWorld(), Step.SequenceAsset, Settings, OutActor);
            }

            if (CurrentSequencePlayer)
            {
                if (Player)
                Player->ChangeCutsceneIMC();
                // ✅ 여기에서 델리게이트 바인딩
                CurrentSequencePlayer->OnFinished.RemoveDynamic(this, &ADCutSceneManager::HandleSequenceFinished);
                CurrentSequencePlayer->OnFinished.AddDynamic(this, &ADCutSceneManager::HandleSequenceFinished);
                CurrentSequencePlayer->Play();
            }
        }
            break;

    case ECutsceneStepType::SequenceWithPC:
        if (Step.SequenceAsset)
        {
            FMovieSceneSequencePlaybackSettings Settings;
            ALevelSequenceActor* OutActor{nullptr};
            if (!CurrentSequencePlayer)
            {
                CurrentSequencePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
                    GetWorld(), Step.SequenceAsset, Settings, OutActor);
            }
            if (CurrentSequencePlayer)
            {
                
                if (OutActor && CachedPlayerCharacter)
                {
                    
                    if (UAnimInstance* AnimInstance = CachedPlayerCharacter->GetMesh()->GetAnimInstance())
                    {
                        // 너희 팀의 커스텀 애님 인스턴스로 캐스팅
                        if (UDPlayerAnimInstance* MyAnimInstance = Cast<UDPlayerAnimInstance>(AnimInstance))
                        {
                            MyAnimInstance->SetCinematic(true);
                            UE_LOG(LogTemp, Log, TEXT("SetCinematic(true) called."));
                        }
                    }
                    //ADPlayer* Player = Cast<ADPlayer>(CachedPlayerCharacter);
                    //UDCameraComponent* PlayerCamera = Player->GetCameraComponent();
                    OutActor->SetBindingByTag(TEXT("PlayerCharacter"), {CachedPlayerCharacter}, false);

                    //바인드 잘 되었는지 확인하는 로직
                    FName BindingName = TEXT("PlayerCharacter");
                    TArray<FMovieSceneObjectBindingID> Bindings = OutActor->FindNamedBindings(BindingName);
                    if (Bindings.Num() != 1)
                    {
                        UE_LOG(LogTemp, Error, TEXT("PlayerCharacter didn't bound to sequence."));
                    }
                    ////
                }

                // 시네마틱 모드(입력과 UI 차단)
                if (Step.bBlockInput && CachedPlayerController)
                {
                    CachedPlayerController->SetCinematicMode(true, true, true);
                    //CachedPlayerController->SetIgnoreMoveInput(true);
                    //CachedPlayerController->SetIgnoreLookInput(true);
                    //DisableInput(CachedPlayerController);
                }
                
                if (Player)
                {
                    Player->ChangeCutsceneIMC();
                }
                // ✅ 여기에서 델리게이트 바인딩
                CurrentSequencePlayer->OnFinished.RemoveDynamic(this, &ADCutSceneManager::HandleSequenceFinished);
                CurrentSequencePlayer->OnFinished.AddDynamic(this, &ADCutSceneManager::HandleSequenceFinished);
                CurrentSequencePlayer->Play();
            }
        }
        break;

        case ECutsceneStepType::TransitionToGameplay:
        if (bIsPlayingCutscene == true)
        {
            bIsPlayingCutscene = false;
        }
        RestorePlayerState();
        for (auto& Actor : Step.TargetActors)
        {
            if (Actor && Actor->GetClass()->ImplementsInterface(UDCutSceneEvent::StaticClass()))
            {
                IDCutSceneEvent::Execute_OnCutsceneEventTriggered(Actor);
            }
        }

        break;
    }


    

    // if (Step.bAutoProceed)
    // {
    //     GetWorld()->GetTimerManager().SetTimer(
    //         DelayTimerHandle,
    //         this, &ADCutSceneManager::ProceedToNextStep,
    //         Step.DelayBeforeNextStep, false);
    // }
}

void ADCutSceneManager::HandleMediaEnd()
{
    UE_LOG(LogTemp, Log, TEXT("Media playback ended. Proceeding to next step."));
    if (MediaPlayer)
    {
        if (MediaPlayer->OnEndReached.IsAlreadyBound(this, &ADCutSceneManager::HandleMediaEnd))
        {
            MediaPlayer->OnEndReached.RemoveDynamic(this, &ADCutSceneManager::HandleMediaEnd);
        }
    }
    ProceedToNextStep();
}

void ADCutSceneManager::ProceedToNextStep()
{
    int32 NextStepIndex = CurrentStepIndex + 1;
    const FCutsceneStep& Step = CutsceneSteps[CurrentStepIndex];
    
    if (CutsceneSteps.IsValidIndex(NextStepIndex))
    {
        CleanPrimaryCutscene();
        
        PlayStep(NextStepIndex);
    }
    else
    {
        // 시퀀스 끝. 원래 상태 복원
        RestorePlayerState();
        UE_LOG(LogTemp, Warning, TEXT("No more cutscene steps. Cutscene ended."));
    }
}

void ADCutSceneManager::RestorePlayerState()
{
    if (CachedPlayerController)
    {
        // 기존 시퀀서, 영상 삭제
        // if (CurrentSequencePlayer)
        // {
        //     CurrentSequencePlayer->OnFinished.RemoveDynamic(this, &ADCutSceneManager::HandleSequenceFinished);
        //     CurrentSequencePlayer->Stop();
        //     CurrentSequencePlayer = nullptr;
        // }
        //
        // if (MediaPlayer && MediaPlayer->IsPlaying())
        // {
        //     MediaPlayer->Pause();
        //     MediaPlayer->Close();
        // }
        //
        // if (CutsceneMediaWidget)
        // {
        //     CutsceneMediaWidget->RemoveFromParent();
        //     CutsceneMediaWidget = nullptr;
        // }
        //포커스 돌려놓기
        FInputModeGameOnly GameOnlyMode;
        CachedPlayerController->SetInputMode(GameOnlyMode);
        
        //플레이 UI 되돌리기
        GetGameInstance<UDGameInstance>()->GetUIManager()->SetVisibleMainHUD(true);
        if (ADPlayer* Player = Cast<ADPlayer>(CachedPlayerCharacter))
        {
            Player->GetPlayerSystemWidget()->SetVisible(true);
        }
        
        // 입력 허용 및 오토 무브 해제

        CachedPlayerController->SetCinematicMode(false, true, true);
        
        if (ADPlayer* Player = Cast<ADPlayer>(CachedPlayerCharacter))
        {
            Player->ChangePlayerIMC();
            if (Player->bAutoRunning)
            {
                Player->bAutoRunning = false;
            }

            // 플레이어 위치 초기화
            Player->SetActorLocationAndRotation(InitialLocation, InitialRotation);
        }

        
        
        

        if (UAnimInstance* AnimInstance = CachedPlayerCharacter->GetMesh()->GetAnimInstance())
        {
            if (UDPlayerAnimInstance* MyAnimInstance = Cast<UDPlayerAnimInstance>(AnimInstance))
            {
                MyAnimInstance->SetCinematic(false);
                UE_LOG(LogTemp, Log, TEXT("SetCinematic(false) called."));
            }
        }
            //
            //         
            //


            // 카메라 시점 복구
            // FViewTargetTransitionParams Blend;
            // Blend.BlendTime = 2.0f;
            // CachedPlayerController->SetViewTarget(OriginalViewTarget), Blend);
        

        // UI 복원 (필요시)
        if (bWasUIVisible)
        {
            // TODO: UI 재생성 코드 삽입
        }

        bIsPlayingCutscene = false;

        UE_LOG(LogTemp, Log, TEXT("Player state restored. Control returned to player."));
        
        FTimerHandle TimerHandle;
        GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ADCutSceneManager::SetMainHUDVisible, 0.5f, false);
    }
}

void ADCutSceneManager::OnFadeOutFinished_Handler()
{
    SkipCutscene();
    CutsceneHUD->PlayFadeIn();
    CutsceneHUD->LetterboxOut();
    CutsceneHUD->HideSkipInfo();
}

void ADCutSceneManager::OnFadeInFinished_Handler()
{
    //컷신 UI 삭제
    ClearCutsceneUI();
}

void ADCutSceneManager::SetMainHUDVisible()
{
    UDUIManager* UIManager = GetGameInstance<UDGameInstance>()->GetUIManager();
    if (UIManager)
    {
        UDMainHUD* MainHUD = UIManager->GetMainHUD();
        if (MainHUD && !MainHUD->IsVisible())
        {
            MainHUD->SetVisibility(ESlateVisibility::Visible);
        }
    }
}

void ADCutSceneManager::OnLetterboxOut_Handler()
{
    //컷신 UI 삭제
    ClearCutsceneUI();
    
}

void ADCutSceneManager::ClearCutsceneUI()
{
    if (CutsceneHUD)
    {
        CutsceneHUD->RemoveFromParent();
        CutsceneHUD = nullptr;
    }
}

