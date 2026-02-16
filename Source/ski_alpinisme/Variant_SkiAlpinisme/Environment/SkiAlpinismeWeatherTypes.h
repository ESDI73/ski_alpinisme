// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "SkiAlpinismeWeatherTypes.generated.h"

/** Current weather condition */
UENUM(BlueprintType)
enum class ESkiWeatherType : uint8
{
	Clear,
	Cloudy,
	Snowing,
	Blizzard,
	Fog
};

/** Full weather state used for interpolation between presets */
USTRUCT(BlueprintType)
struct FSkiWeatherState
{
	GENERATED_BODY()

	/** Maximum visibility distance in centimeters */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather")
	float VisibilityDistance = 100000.0f;

	/** Wind velocity vector */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather")
	FVector WindVelocity = FVector::ZeroVector;

	/** Snowfall rate (0 = none, 1 = heavy) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float SnowfallRate = 0.0f;

	/** Temperature offset applied on top of altitude-based temperature */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather")
	float TemperatureOffset = 0.0f;

	/** Fog density (0 = none, 1 = opaque) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float FogDensity = 0.0f;

	/** If set, overrides the detected surface type (e.g. blizzard turns everything to powder) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weather")
	ESkiSurfaceType SurfaceTypeOverride = ESkiSurfaceType::Unknown;
};
