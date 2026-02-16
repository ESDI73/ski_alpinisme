// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "SkiAlpinismeEnvironmentQuery.generated.h"

class USkiAlpinismeTerrainQuery;
class ASkiAlpinismeWeatherManager;

/**
 *  World subsystem that combines terrain and weather queries
 *  to provide high-level environment information.
 */
UCLASS()
class USkiAlpinismeEnvironmentQuery : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	/** Initialize the subsystem */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Sets the weather manager reference for combined queries */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Environment")
	void SetWeatherManager(ASkiAlpinismeWeatherManager* InManager);

	/**
	 *  Returns temperature at a location, combining mountain profile with weather offset.
	 *  If no mountain profile is set, returns a default temperature plus the weather offset.
	 */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Environment")
	float GetTemperatureAtLocation(const FVector& Location) const;

	/**
	 *  Returns the effective surface type at a location.
	 *  If weather provides a surface type override (e.g. blizzard -> powder),
	 *  that takes priority over the terrain-detected surface.
	 */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Environment")
	ESkiSurfaceType GetEffectiveSurfaceType(const FVector& Location) const;

	/**
	 *  Returns combined avalanche risk (0 to 1) at a location.
	 *  Factors in slope angle, surface type, mountain zone, and weather conditions.
	 */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Environment")
	float GetAvalancheRisk(const FVector& Location) const;

protected:

	/** Cached pointer to the terrain query subsystem (same world) */
	UPROPERTY()
	TObjectPtr<USkiAlpinismeTerrainQuery> TerrainQuery;

	/** Reference to the active weather manager */
	UPROPERTY()
	TObjectPtr<ASkiAlpinismeWeatherManager> WeatherManager;
};
