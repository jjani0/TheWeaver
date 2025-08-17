// Fill out your copyright notice in the Description page of Project Settings.

#include "DMonsterAIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
// #include "Perception/AISenseConfig_Team.h"
// #include "Perception/AISenseConfig_Damage.h"

#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"

void ADMonsterAIController::BeginPlay()
{
    Super::BeginPlay();
    
    APawn* PossessedMonsterPawn = GetPawn();

    if (DMonsterAIBehaviorTree != nullptr)
    {
        RunBehaviorTree(DMonsterAIBehaviorTree);
        
        if (PossessedMonsterPawn != nullptr)
        {
            GetBlackboardComponent()->SetValueAsVector(TEXT("StartLocation"), PossessedMonsterPawn->GetActorLocation());
        }
    }
}

void ADMonsterAIController::Tick(float DeltaTime) //1프레임당이니까 나중에 체크해보고 프레임 떨어지면 수정
{
    Super::Tick(DeltaTime);
}


ADMonsterAIController::ADMonsterAIController(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    MonsterTeamId = FGenericTeamId(1);

    // AIPerceptionComponent 생성 및 설정
    DMonsterPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AI Perception Component"));
    SetPerceptionComponent(*DMonsterPerceptionComponent);
    DMonsterPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ADMonsterAIController::OnEnemyPerceptionUpdated);
    
    // 시야 감지
    AISenseConfig_Sight = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("Sight Config"));
    if (AISenseConfig_Sight)
    {
        DMonsterPerceptionComponent->ConfigureSense(*AISenseConfig_Sight);
        
        AISenseConfig_Sight->SightRadius = 700.0f;
        AISenseConfig_Sight->LoseSightRadius = 1000.0f;
        AISenseConfig_Sight->PeripheralVisionAngleDegrees = 60.0f; 
        AISenseConfig_Sight->SetMaxAge(1.0f);
        AISenseConfig_Sight->DetectionByAffiliation.bDetectEnemies = true;  
        AISenseConfig_Sight->DetectionByAffiliation.bDetectNeutrals = true;
        AISenseConfig_Sight->DetectionByAffiliation.bDetectFriendlies = true;
    }

    // 청각 감지
    AISenseConfig_Hearing = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("Hearing Config"));
    if (AISenseConfig_Hearing)
    {
        DMonsterPerceptionComponent->ConfigureSense(*AISenseConfig_Hearing);
        
        AISenseConfig_Hearing->HearingRange = 1000.0f;
        AISenseConfig_Hearing->SetMaxAge(5.0f);
        AISenseConfig_Hearing->DetectionByAffiliation.bDetectEnemies = true;
        AISenseConfig_Hearing->DetectionByAffiliation.bDetectNeutrals = true;
        AISenseConfig_Hearing->DetectionByAffiliation.bDetectFriendlies = true;
    }
    
    // // UAISenseConfig_Team 설정
    // AISenseConfig_Team = CreateDefaultSubobject<UAISenseConfig_Team>(TEXT("Team Config"));
    // if (AISenseConfig_Team)
    // {
    //     DMonsterPerceptionComponent->ConfigureSense(*AISenseConfig_Team);
    //     // AISenseConfig_Team->SetMaxAge(5.0f); 
    // }

    // // UAISenseConfig_Damage 설정
    // AISenseConfig_Damage = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("Damage Config"));
    // if (AISenseConfig_Damage)
    // {
    //     DMonsterPerceptionComponent->ConfigureSense(*AISenseConfig_Damage);
    //     // AISenseConfig_Damage->SetMaxAge(5.0f);
    // }
}

ETeamAttitude::Type ADMonsterAIController::GetTeamAttitudeTowards(const AActor& Other) const
{
    const APawn* PawnToCheck  = Cast<const APawn>(&Other);
    const IGenericTeamAgentInterface* OtherTeamAgent = Cast<IGenericTeamAgentInterface>(PawnToCheck->GetController());

    if (OtherTeamAgent && OtherTeamAgent->GetGenericTeamId() != GetGenericTeamId())
    {
        return ETeamAttitude::Hostile;
    }
    return  ETeamAttitude::Friendly;
}



void ADMonsterAIController::OnEnemyPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    if (!GetBlackboardComponent())
    {
        UE_LOG(LogTemp, Error, TEXT("ADMonsterAIController: Blackboard Component is null!"));
        return;
    }
    
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    if (Actor == PlayerPawn)
    {
        // 감지 성공 여부 확인
        if (Stimulus.WasSuccessfullySensed())
        {
            // 블랙보드에 플레이어 위치 업데이트
            GetBlackboardComponent()->SetValueAsObject(TEXT("TargetDPlayer"), Actor);
            GetBlackboardComponent()->SetValueAsVector(TEXT("DPlayerLocation"), Stimulus.StimulusLocation);
            GetBlackboardComponent()->SetValueAsBool(TEXT("IsDPlayerDetected"), true);
        }
        else
        {
            // 블랙보드에서 플레이어 위치 제거
            GetBlackboardComponent()->ClearValue(TEXT("TargetDPlayer"));
            GetBlackboardComponent()->ClearValue(TEXT("DPlayerLocation"));
            GetBlackboardComponent()->SetValueAsVector(TEXT("LastKnowDPlayerLocation"), Stimulus.StimulusLocation);
            GetBlackboardComponent()->SetValueAsBool(TEXT("IsDPlayerDetected"), false);
        }
    }
}