// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkiAlpinismeAvalancheZone.generated.h"

class UBoxComponent;
class USkiAlpinismeEnvironmentQuery;

DECLARE_LOG_CATEGORY_EXTERN(LogSkiAlpinismeAvalanche, Log, All);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAvalancheTriggered, ASkiAlpinismeAvalancheZone*, Zone, AActor*, TriggeringActor);

/**
 *  Volume that monitors avalanche risk and triggers avalanches when conditions are met.
 *  Abstract: designers should create a Blueprint subclass to implement visual/audio effects.
 */
UCLASS(abstract)
class ASkiAlpinismeAvalancheZone : public AActor
{
	GENERATED_BODY()

	/** Collision box volume defining the avalanche zone */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess="true"))
	UBoxComponent* Box;

public:

	/** Constructor */
	ASkiAlpinismeAvalancheZone();

	/** Delegate broadcast when an avalanche is triggered */
	UPROPERTY(BlueprintAssignable, Category="Avalanche")
	FOnAvalancheTriggered OnAvalancheTriggered;

protected:

	/** Risk threshold above which an avalanche may trigger (0-1) */
	UPROPERTY(EditAnywhere, Category="Avalanche", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float RiskThreshold = 0.6f;

	/** Probability of triggering when risk exceeds threshold (0-1) */
	UPROPERTY(EditAnywhere, Category="Avalanche", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float TriggerProbability = 0.5f;

	/** How often to re-evaluate avalanche risk in seconds */
	UPROPERTY(EditAnywhere, Category="Avalanche", meta=(ClampMin=0.5f, Units="s"))
	float CheckInterval = 5.0f;

	/** Cooldown after an avalanche triggers before it can trigger again in seconds */
	UPROPERTY(EditAnywhere, Category="Avalanche", meta=(ClampMin=0.0f, Units="s"))
	float CooldownDuration = 60.0f;

protected:

	/** Initialization */
	virtual void BeginPlay() override;

	/** Handles player entering the avalanche zone */
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	/** Handles player leaving the avalanche zone */
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	/** Periodically evaluates avalanche risk and may trigger */
	void EvaluateAvalancheRisk();

	/**
	 *  Blueprint hook for designers to implement avalanche visual/audio effects.
	 *  Called when an avalanche is triggered.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category="Avalanche")
	void BP_TriggerAvalanche(AActor* TriggeringActor);

	/** Actor currently inside the zone (the player) */
	UPROPERTY()
	TObjectPtr<AActor> OverlappingActor;

	/** Timer for periodic risk evaluation */
	FTimerHandle RiskCheckTimerHandle;

	/** Timer for cooldown after triggering */
	FTimerHandle CooldownTimerHandle;

	/** Whether the zone is currently in cooldown */
	bool bIsInCooldown = false;

	/** Cached environment query subsystem */
	UPROPERTY()
	TObjectPtr<USkiAlpinismeEnvironmentQuery> EnvironmentQuery;
};
