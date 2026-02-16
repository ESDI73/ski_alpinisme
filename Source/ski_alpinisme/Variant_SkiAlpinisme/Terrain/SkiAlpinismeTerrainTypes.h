// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SkiAlpinismeTerrainTypes.generated.h"

/** Type of surface the ski is on */
UENUM(BlueprintType)
enum class ESkiSurfaceType : uint8
{
	Powder,
	Packed,
	Crust,
	Ice,
	Rock,
	Grass,
	Unknown
};

/** Mountain altitude zone */
UENUM(BlueprintType)
enum class EMountainZone : uint8
{
	Valley,
	Treeline,
	Alpine,
	Glacier,
	Summit
};

/** Result of a terrain query at a given world location */
USTRUCT(BlueprintType)
struct FTerrainQueryResult
{
	GENERATED_BODY()

	/** Slope angle in degrees (0 = flat, 90 = vertical) */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	float SlopeAngle = 0.0f;

	/** Direction the slope faces (downhill direction) */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	FVector SlopeDirection = FVector::ZeroVector;

	/** Surface normal at the queried point */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	FVector SurfaceNormal = FVector::UpVector;

	/** Altitude (Z world coordinate) at the queried point */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	float Altitude = 0.0f;

	/** Type of surface detected */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	ESkiSurfaceType SurfaceType = ESkiSurfaceType::Unknown;

	/** Current snow depth in centimeters */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	float SnowDepth = 0.0f;

	/** Mountain zone at this altitude */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	EMountainZone MountainZone = EMountainZone::Valley;

	/** Whether the query returned a valid result */
	UPROPERTY(BlueprintReadOnly, Category="Terrain")
	bool bIsValid = false;
};
