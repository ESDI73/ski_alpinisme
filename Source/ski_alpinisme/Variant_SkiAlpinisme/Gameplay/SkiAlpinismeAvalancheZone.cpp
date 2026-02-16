// Copyright Epic Games, Inc. All Rights Reserved.


#include "SkiAlpinismeAvalancheZone.h"
#include "SkiAlpinismeEnvironmentQuery.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY(LogSkiAlpinismeAvalanche);

ASkiAlpinismeAvalancheZone::ASkiAlpinismeAvalancheZone()
{
	PrimaryActorTick.bCanEverTick = false;

	// create the box volume
	RootComponent = Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	check(Box);

	Box->SetBoxExtent(FVector(1000.0f, 1000.0f, 500.0f));
	Box->SetCollisionProfileName(FName("OverlapAllDynamic"));

	// bind overlap events
	Box->OnComponentBeginOverlap.AddDynamic(this, &ASkiAlpinismeAvalancheZone::OnOverlapBegin);
	Box->OnComponentEndOverlap.AddDynamic(this, &ASkiAlpinismeAvalancheZone::OnOverlapEnd);
}

void ASkiAlpinismeAvalancheZone::BeginPlay()
{
	Super::BeginPlay();

	// cache the environment query subsystem
	EnvironmentQuery = GetWorld()->GetSubsystem<USkiAlpinismeEnvironmentQuery>();
}

void ASkiAlpinismeAvalancheZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// only respond to player-controlled characters
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character || !Character->IsPlayerControlled())
	{
		return;
	}

	OverlappingActor = OtherActor;

	UE_LOG(LogSkiAlpinismeAvalanche, Log, TEXT("Player entered avalanche zone: %s"), *GetName());

	// start periodic risk evaluation
	GetWorldTimerManager().SetTimer(
		RiskCheckTimerHandle,
		this,
		&ASkiAlpinismeAvalancheZone::EvaluateAvalancheRisk,
		CheckInterval,
		true,
		0.0f
	);
}

void ASkiAlpinismeAvalancheZone::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor != OverlappingActor)
	{
		return;
	}

	UE_LOG(LogSkiAlpinismeAvalanche, Log, TEXT("Player left avalanche zone: %s"), *GetName());

	OverlappingActor = nullptr;

	// stop risk evaluation
	GetWorldTimerManager().ClearTimer(RiskCheckTimerHandle);
}

void ASkiAlpinismeAvalancheZone::EvaluateAvalancheRisk()
{
	if (bIsInCooldown || !OverlappingActor || !EnvironmentQuery)
	{
		return;
	}

	const float Risk = EnvironmentQuery->GetAvalancheRisk(OverlappingActor->GetActorLocation());

	UE_LOG(LogSkiAlpinismeAvalanche, Verbose, TEXT("Avalanche risk at %s: %.2f (threshold: %.2f)"),
		*GetName(), Risk, RiskThreshold);

	if (Risk < RiskThreshold)
	{
		return;
	}

	// risk exceeds threshold, roll for trigger probability
	if (FMath::FRand() > TriggerProbability)
	{
		return;
	}

	// trigger the avalanche
	UE_LOG(LogSkiAlpinismeAvalanche, Warning, TEXT("AVALANCHE TRIGGERED in zone: %s (risk: %.2f)"),
		*GetName(), Risk);

	BP_TriggerAvalanche(OverlappingActor);
	OnAvalancheTriggered.Broadcast(this, OverlappingActor);

	// enter cooldown
	bIsInCooldown = true;
	GetWorldTimerManager().SetTimer(
		CooldownTimerHandle,
		[this]() { bIsInCooldown = false; },
		CooldownDuration,
		false
	);
}
