// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "SkiAlpinismeMountainProfile.generated.h"

/** Defines a single altitude zone on the mountain */
USTRUCT(BlueprintType)
struct FMountainZoneDefinition
{
	GENERATED_BODY()

	/** The zone this definition describes */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone")
	EMountainZone Zone = EMountainZone::Valley;

	/** Minimum altitude (in world Z units) for this zone */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone", meta=(Units="cm"))
	float MinAltitude = 0.0f;

	/** Base temperature at the bottom of this zone in degrees Celsius */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone")
	float BaseTemperature = 10.0f;

	/** How exposed this zone is to wind (0 = sheltered, 1 = fully exposed) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float WindExposure = 0.5f;

	/** Vegetation density in this zone (0 = bare, 1 = dense forest) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float VegetationDensity = 0.5f;

	/** Snow coverage ratio (0 = no snow, 1 = fully covered) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float SnowCoverage = 0.5f;

	/** Base avalanche risk in this zone (0 = none, 1 = extreme) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Zone", meta=(ClampMin=0.0f, ClampMax=1.0f))
	float AvalancheRisk = 0.0f;
};

/**
 *  Data asset describing a mountain's altitude profile.
 *  Defines zones sorted by altitude with environmental properties.
 */
UCLASS(BlueprintType)
class USkiAlpinismeMountainProfile : public UDataAsset
{
	GENERATED_BODY()

public:

	/** Display name of the mountain */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Mountain")
	FName MountainName;

	/** Altitude of the summit in world Z units */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Mountain", meta=(Units="cm"))
	float SummitAltitude = 400000.0f;

	/** Temperature drop rate per 100m of altitude gain in degrees Celsius */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Mountain")
	float TemperatureLapseRate = 0.65f;

	/** Zone definitions sorted from lowest to highest altitude */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Mountain")
	TArray<FMountainZoneDefinition> Zones;

	/** Returns the mountain zone for a given altitude */
	UFUNCTION(BlueprintCallable, Category="Mountain")
	EMountainZone GetZoneForAltitude(float Altitude) const;

	/** Returns the temperature at a given altitude based on the zone profile */
	UFUNCTION(BlueprintCallable, Category="Mountain")
	float GetTemperatureAtAltitude(float Altitude) const;

	/** Returns the zone definition for a given altitude, or nullptr if no zones are defined */
	const FMountainZoneDefinition* GetZoneDefinitionForAltitude(float Altitude) const;
};
