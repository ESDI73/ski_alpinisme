// Copyright Epic Games, Inc. All Rights Reserved.


#include "SkiAlpinismeEnvironmentQuery.h"
#include "SkiAlpinismeTerrainQuery.h"
#include "SkiAlpinismeWeatherManager.h"
#include "SkiAlpinismeMountainProfile.h"
#include "SkiAlpinismeSurfaceData.h"
#include "Engine/World.h"

void USkiAlpinismeEnvironmentQuery::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// cache the terrain query subsystem from the same world
	TerrainQuery = GetWorld()->GetSubsystem<USkiAlpinismeTerrainQuery>();
}

void USkiAlpinismeEnvironmentQuery::SetWeatherManager(ASkiAlpinismeWeatherManager* InManager)
{
	WeatherManager = InManager;
}

float USkiAlpinismeEnvironmentQuery::GetTemperatureAtLocation(const FVector& Location) const
{
	float BaseTemperature = 15.0f;

	// get temperature from mountain profile if available
	if (TerrainQuery)
	{
		USkiAlpinismeMountainProfile* Profile = TerrainQuery->GetMountainProfile();
		if (Profile)
		{
			const float Altitude = TerrainQuery->GetAltitude(Location);
			BaseTemperature = Profile->GetTemperatureAtAltitude(Altitude);
		}
	}

	// apply weather temperature offset
	if (WeatherManager)
	{
		BaseTemperature += WeatherManager->GetCurrentWeatherState().TemperatureOffset;
	}

	return BaseTemperature;
}

ESkiSurfaceType USkiAlpinismeEnvironmentQuery::GetEffectiveSurfaceType(const FVector& Location) const
{
	// check weather override first
	if (WeatherManager)
	{
		const ESkiSurfaceType Override = WeatherManager->GetCurrentWeatherState().SurfaceTypeOverride;
		if (Override != ESkiSurfaceType::Unknown)
		{
			return Override;
		}
	}

	// fall back to terrain-detected surface
	if (TerrainQuery)
	{
		return TerrainQuery->GetSurfaceType(Location);
	}

	return ESkiSurfaceType::Unknown;
}

float USkiAlpinismeEnvironmentQuery::GetAvalancheRisk(const FVector& Location) const
{
	if (!TerrainQuery)
	{
		return 0.0f;
	}

	const FTerrainQueryResult TerrainResult = TerrainQuery->QueryTerrain(Location);
	if (!TerrainResult.bIsValid)
	{
		return 0.0f;
	}

	// base risk from slope angle (steep slopes are more dangerous)
	// slopes under 25 degrees have minimal risk, 25-45 is the danger zone
	float SlopeRisk = 0.0f;
	if (TerrainResult.SlopeAngle > 25.0f)
	{
		SlopeRisk = FMath::GetMappedRangeValueClamped(
			FVector2D(25.0f, 45.0f),
			FVector2D(0.0f, 1.0f),
			TerrainResult.SlopeAngle
		);
	}

	// zone-based risk from mountain profile
	float ZoneRisk = 0.0f;
	USkiAlpinismeMountainProfile* Profile = TerrainQuery->GetMountainProfile();
	if (Profile)
	{
		const FMountainZoneDefinition* ZoneDef = Profile->GetZoneDefinitionForAltitude(TerrainResult.Altitude);
		if (ZoneDef)
		{
			ZoneRisk = ZoneDef->AvalancheRisk;
		}
	}

	// surface-based risk multiplier
	float SurfaceMultiplier = 1.0f;
	ESkiSurfaceType EffectiveSurface = GetEffectiveSurfaceType(Location);
	if (const USkiAlpinismeSurfaceData* SurfData = TerrainQuery->GetSurfaceDataForType(EffectiveSurface))
	{
		SurfaceMultiplier = SurfData->AvalancheRiskMultiplier;
	}

	// weather-based risk boost (heavy snowfall increases avalanche risk)
	float WeatherBoost = 0.0f;
	if (WeatherManager)
	{
		const FSkiWeatherState& Weather = WeatherManager->GetCurrentWeatherState();
		WeatherBoost = Weather.SnowfallRate * 0.3f;
	}

	// combine all factors
	const float CombinedRisk = (SlopeRisk * 0.4f + ZoneRisk * 0.3f + WeatherBoost) * SurfaceMultiplier;
	return FMath::Clamp(CombinedRisk, 0.0f, 1.0f);
}
