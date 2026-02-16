// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkiAlpinismeWeatherTypes.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "SkiAlpinismeWeatherManager.generated.h"

class USkiAlpinismeMountainProfile;

DECLARE_LOG_CATEGORY_EXTERN(LogSkiAlpinismeWeather, Log, All);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeatherTransitionComplete, ESkiWeatherType, NewWeatherType);

/**
 *  Actor that manages the weather state machine for the ski alpinisme variant.
 *  Provides data-driven weather presets with smooth interpolation between states.
 *  Abstract: designers should create a Blueprint subclass to implement visual effects.
 */
UCLASS(abstract)
class ASkiAlpinismeWeatherManager : public AActor
{
	GENERATED_BODY()

public:

	/** Constructor */
	ASkiAlpinismeWeatherManager();

protected:

	/** Map of weather type to preset state */
	UPROPERTY(EditAnywhere, Category="Weather|Presets")
	TMap<ESkiWeatherType, FSkiWeatherState> WeatherPresets;

	/** Duration of weather transitions in seconds */
	UPROPERTY(EditAnywhere, Category="Weather|Transition", meta=(ClampMin=0.0f, ClampMax=120.0f, Units="s"))
	float TransitionDuration = 30.0f;

	/** If true, weather will change automatically at random intervals */
	UPROPERTY(EditAnywhere, Category="Weather|Auto")
	bool bAutoChangeWeather = false;

	/** Minimum time between automatic weather changes in seconds */
	UPROPERTY(EditAnywhere, Category="Weather|Auto", meta=(ClampMin=10.0f, EditCondition="bAutoChangeWeather", Units="s"))
	float AutoChangeMinInterval = 60.0f;

	/** Maximum time between automatic weather changes in seconds */
	UPROPERTY(EditAnywhere, Category="Weather|Auto", meta=(ClampMin=10.0f, EditCondition="bAutoChangeWeather", Units="s"))
	float AutoChangeMaxInterval = 300.0f;

	/** Reference to the mountain profile for altitude-adjusted wind */
	UPROPERTY(EditAnywhere, Category="Weather|Environment")
	TObjectPtr<USkiAlpinismeMountainProfile> MountainProfile;

public:

	/** Delegate broadcast when a weather transition completes */
	UPROPERTY(BlueprintAssignable, Category="Weather")
	FOnWeatherTransitionComplete OnWeatherTransitionComplete;

	/** Transitions to a new weather type over the configured duration */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Weather")
	void TransitionToWeather(ESkiWeatherType NewWeatherType);

	/** Gets the current interpolated weather state */
	UFUNCTION(BlueprintPure, Category="Ski Alpinisme|Weather")
	FSkiWeatherState GetCurrentWeatherState() const { return CurrentWeatherState; }

	/** Gets the current weather type (target of any active transition) */
	UFUNCTION(BlueprintPure, Category="Ski Alpinisme|Weather")
	ESkiWeatherType GetCurrentWeatherType() const { return CurrentWeatherType; }

	/** Returns wind velocity adjusted by altitude zone exposure */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Weather")
	FVector GetWindAtLocation(const FVector& Location) const;

protected:

	/** Called every frame to update weather interpolation */
	virtual void Tick(float DeltaTime) override;

	/** Initialization */
	virtual void BeginPlay() override;

	/**
	 *  Blueprint hook for designers to apply weather state to visual systems
	 *  (fog, particle effects, post-process, lighting, etc.)
	 */
	UFUNCTION(BlueprintImplementableEvent, Category="Weather")
	void BP_ApplyWeatherState(const FSkiWeatherState& WeatherState);

	/** Notifies all registered weather listeners of the new state */
	void NotifyWeatherListeners();

	/** Schedules the next automatic weather change */
	void ScheduleNextAutoChange();

	/** Called by timer to trigger an automatic weather change */
	void OnAutoChangeTimer();

	/** Interpolates between two weather states */
	static FSkiWeatherState LerpWeatherState(const FSkiWeatherState& A, const FSkiWeatherState& B, float Alpha);

	/** Current active weather type */
	ESkiWeatherType CurrentWeatherType = ESkiWeatherType::Clear;

	/** Current interpolated weather state */
	FSkiWeatherState CurrentWeatherState;

	/** State we are transitioning from */
	FSkiWeatherState TransitionFromState;

	/** State we are transitioning to */
	FSkiWeatherState TransitionToState;

	/** Current transition progress (0 to 1) */
	float TransitionAlpha = 1.0f;

	/** Whether a transition is currently in progress */
	bool bIsTransitioning = false;

	/** Timer handle for automatic weather changes */
	FTimerHandle AutoChangeTimerHandle;
};
