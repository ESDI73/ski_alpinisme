// Copyright Epic Games, Inc. All Rights Reserved.


#include "SkiAlpinismeWeatherManager.h"
#include "SkiAlpinismeMountainProfile.h"
#include "SkiAlpinismeWeatherListener.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY(LogSkiAlpinismeWeather);

ASkiAlpinismeWeatherManager::ASkiAlpinismeWeatherManager()
{
	PrimaryActorTick.bCanEverTick = true;

	// set up default weather presets
	FSkiWeatherState ClearState;
	ClearState.VisibilityDistance = 100000.0f;
	ClearState.WindVelocity = FVector(50.0f, 0.0f, 0.0f);
	ClearState.SnowfallRate = 0.0f;
	ClearState.TemperatureOffset = 0.0f;
	ClearState.FogDensity = 0.0f;
	ClearState.SurfaceTypeOverride = ESkiSurfaceType::Unknown;
	WeatherPresets.Add(ESkiWeatherType::Clear, ClearState);

	FSkiWeatherState CloudyState;
	CloudyState.VisibilityDistance = 50000.0f;
	CloudyState.WindVelocity = FVector(150.0f, 50.0f, 0.0f);
	CloudyState.SnowfallRate = 0.0f;
	CloudyState.TemperatureOffset = -2.0f;
	CloudyState.FogDensity = 0.1f;
	CloudyState.SurfaceTypeOverride = ESkiSurfaceType::Unknown;
	WeatherPresets.Add(ESkiWeatherType::Cloudy, CloudyState);

	FSkiWeatherState SnowingState;
	SnowingState.VisibilityDistance = 20000.0f;
	SnowingState.WindVelocity = FVector(200.0f, 100.0f, 0.0f);
	SnowingState.SnowfallRate = 0.5f;
	SnowingState.TemperatureOffset = -5.0f;
	SnowingState.FogDensity = 0.3f;
	SnowingState.SurfaceTypeOverride = ESkiSurfaceType::Unknown;
	WeatherPresets.Add(ESkiWeatherType::Snowing, SnowingState);

	FSkiWeatherState BlizzardState;
	BlizzardState.VisibilityDistance = 3000.0f;
	BlizzardState.WindVelocity = FVector(800.0f, 400.0f, 50.0f);
	BlizzardState.SnowfallRate = 1.0f;
	BlizzardState.TemperatureOffset = -15.0f;
	BlizzardState.FogDensity = 0.8f;
	BlizzardState.SurfaceTypeOverride = ESkiSurfaceType::Powder;
	WeatherPresets.Add(ESkiWeatherType::Blizzard, BlizzardState);

	FSkiWeatherState FogState;
	FogState.VisibilityDistance = 5000.0f;
	FogState.WindVelocity = FVector(30.0f, 10.0f, 0.0f);
	FogState.SnowfallRate = 0.0f;
	FogState.TemperatureOffset = -1.0f;
	FogState.FogDensity = 0.9f;
	FogState.SurfaceTypeOverride = ESkiSurfaceType::Unknown;
	WeatherPresets.Add(ESkiWeatherType::Fog, FogState);
}

void ASkiAlpinismeWeatherManager::BeginPlay()
{
	Super::BeginPlay();

	// initialize to the current weather type preset
	if (const FSkiWeatherState* Preset = WeatherPresets.Find(CurrentWeatherType))
	{
		CurrentWeatherState = *Preset;
	}

	BP_ApplyWeatherState(CurrentWeatherState);

	UE_LOG(LogSkiAlpinismeWeather, Log, TEXT("Weather manager initialized with type: %s"),
		*UEnum::GetValueAsString(CurrentWeatherType));

	if (bAutoChangeWeather)
	{
		ScheduleNextAutoChange();
	}
}

void ASkiAlpinismeWeatherManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsTransitioning)
	{
		return;
	}

	// advance the transition
	const float TransitionRate = (TransitionDuration > 0.0f) ? (1.0f / TransitionDuration) : 100.0f;
	TransitionAlpha = FMath::Min(TransitionAlpha + DeltaTime * TransitionRate, 1.0f);

	// interpolate weather state
	CurrentWeatherState = LerpWeatherState(TransitionFromState, TransitionToState, TransitionAlpha);

	// apply the interpolated state to visuals
	BP_ApplyWeatherState(CurrentWeatherState);

	// notify listeners during transition
	NotifyWeatherListeners();

	// check if transition is complete
	if (TransitionAlpha >= 1.0f)
	{
		bIsTransitioning = false;

		UE_LOG(LogSkiAlpinismeWeather, Log, TEXT("Weather transition complete: %s"),
			*UEnum::GetValueAsString(CurrentWeatherType));

		OnWeatherTransitionComplete.Broadcast(CurrentWeatherType);
	}
}

void ASkiAlpinismeWeatherManager::TransitionToWeather(ESkiWeatherType NewWeatherType)
{
	if (NewWeatherType == CurrentWeatherType && !bIsTransitioning)
	{
		return;
	}

	const FSkiWeatherState* TargetPreset = WeatherPresets.Find(NewWeatherType);
	if (!TargetPreset)
	{
		UE_LOG(LogSkiAlpinismeWeather, Warning, TEXT("No preset found for weather type: %s"),
			*UEnum::GetValueAsString(NewWeatherType));
		return;
	}

	UE_LOG(LogSkiAlpinismeWeather, Log, TEXT("Transitioning weather from %s to %s over %.1fs"),
		*UEnum::GetValueAsString(CurrentWeatherType),
		*UEnum::GetValueAsString(NewWeatherType),
		TransitionDuration);

	TransitionFromState = CurrentWeatherState;
	TransitionToState = *TargetPreset;
	CurrentWeatherType = NewWeatherType;
	TransitionAlpha = 0.0f;
	bIsTransitioning = true;
}

FVector ASkiAlpinismeWeatherManager::GetWindAtLocation(const FVector& Location) const
{
	FVector BaseWind = CurrentWeatherState.WindVelocity;

	// adjust wind by altitude zone exposure if mountain profile is available
	if (MountainProfile)
	{
		const FMountainZoneDefinition* ZoneDef = MountainProfile->GetZoneDefinitionForAltitude(Location.Z);
		if (ZoneDef)
		{
			BaseWind *= ZoneDef->WindExposure;
		}
	}

	return BaseWind;
}

void ASkiAlpinismeWeatherManager::NotifyWeatherListeners()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (Actor->Implements<USkiAlpinismeWeatherListener>())
		{
			ISkiAlpinismeWeatherListener::Execute_OnWeatherChanged(Actor, CurrentWeatherState);
		}
	}
}

void ASkiAlpinismeWeatherManager::ScheduleNextAutoChange()
{
	const float Delay = FMath::RandRange(AutoChangeMinInterval, AutoChangeMaxInterval);

	GetWorldTimerManager().SetTimer(
		AutoChangeTimerHandle,
		this,
		&ASkiAlpinismeWeatherManager::OnAutoChangeTimer,
		Delay,
		false
	);
}

void ASkiAlpinismeWeatherManager::OnAutoChangeTimer()
{
	// pick a random weather type different from current
	TArray<ESkiWeatherType> AvailableTypes;
	WeatherPresets.GetKeys(AvailableTypes);
	AvailableTypes.Remove(CurrentWeatherType);

	if (AvailableTypes.Num() > 0)
	{
		const int32 RandomIndex = FMath::RandRange(0, AvailableTypes.Num() - 1);
		TransitionToWeather(AvailableTypes[RandomIndex]);
	}

	// schedule the next change
	ScheduleNextAutoChange();
}

FSkiWeatherState ASkiAlpinismeWeatherManager::LerpWeatherState(const FSkiWeatherState& A, const FSkiWeatherState& B, float Alpha)
{
	FSkiWeatherState Result;

	Result.VisibilityDistance = FMath::Lerp(A.VisibilityDistance, B.VisibilityDistance, Alpha);
	Result.WindVelocity = FMath::Lerp(A.WindVelocity, B.WindVelocity, Alpha);
	Result.SnowfallRate = FMath::Lerp(A.SnowfallRate, B.SnowfallRate, Alpha);
	Result.TemperatureOffset = FMath::Lerp(A.TemperatureOffset, B.TemperatureOffset, Alpha);
	Result.FogDensity = FMath::Lerp(A.FogDensity, B.FogDensity, Alpha);

	// surface type override snaps to the target at the halfway point
	Result.SurfaceTypeOverride = (Alpha < 0.5f) ? A.SurfaceTypeOverride : B.SurfaceTypeOverride;

	return Result;
}
