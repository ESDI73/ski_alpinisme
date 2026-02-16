// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "SkiAlpinismeTerrainQuery.generated.h"

class USkiAlpinismeMountainProfile;
class USkiAlpinismeSurfaceData;
class UPhysicalMaterial;

DECLARE_LOG_CATEGORY_EXTERN(LogSkiAlpinismeTerrain, Log, All);

/**
 *  World subsystem that provides terrain queries for the ski alpinisme variant.
 *  Performs line traces to determine slope, surface type, altitude, and mountain zone.
 */
UCLASS()
class USkiAlpinismeTerrainQuery : public UWorldSubsystem
{
	GENERATED_BODY()

public:

	/** Initialize the subsystem */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Full terrain query at a world location */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Terrain")
	FTerrainQueryResult QueryTerrain(const FVector& Location) const;

	/** Lightweight query: slope angle only */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Terrain")
	float GetSlopeAngle(const FVector& Location) const;

	/** Lightweight query: altitude only */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Terrain")
	float GetAltitude(const FVector& Location) const;

	/** Lightweight query: surface type only */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Terrain")
	ESkiSurfaceType GetSurfaceType(const FVector& Location) const;

	/** Sets the mountain profile used for zone and temperature calculations */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Terrain")
	void SetMountainProfile(USkiAlpinismeMountainProfile* InProfile);

	/** Returns the current mountain profile */
	UFUNCTION(BlueprintPure, Category="Ski Alpinisme|Terrain")
	USkiAlpinismeMountainProfile* GetMountainProfile() const { return MountainProfile; }

	/** Registers a surface data asset, mapping its physical material to a surface type */
	UFUNCTION(BlueprintCallable, Category="Ski Alpinisme|Terrain")
	void RegisterSurfaceData(USkiAlpinismeSurfaceData* InSurfaceData);

	/** Returns the surface data for a given surface type, or nullptr if not registered */
	UFUNCTION(BlueprintPure, Category="Ski Alpinisme|Terrain")
	USkiAlpinismeSurfaceData* GetSurfaceDataForType(ESkiSurfaceType SurfaceType) const;

protected:

	/** Performs a line trace downward from the given location */
	bool TraceDown(const FVector& Location, FHitResult& OutHit) const;

	/** Resolves a physical material to a ski surface type */
	ESkiSurfaceType ResolveSurfaceType(const UPhysicalMaterial* Material) const;

	/** The active mountain profile */
	UPROPERTY()
	TObjectPtr<USkiAlpinismeMountainProfile> MountainProfile;

	/** Map from physical material to surface type for fast lookups */
	TMap<TWeakObjectPtr<UPhysicalMaterial>, ESkiSurfaceType> PhysicalMaterialMap;

	/** Map from surface type to surface data asset */
	UPROPERTY()
	TMap<ESkiSurfaceType, TObjectPtr<USkiAlpinismeSurfaceData>> SurfaceDataMap;

	/** Trace distance downward in centimeters */
	UPROPERTY()
	float TraceDistance = 1000.0f;
};
