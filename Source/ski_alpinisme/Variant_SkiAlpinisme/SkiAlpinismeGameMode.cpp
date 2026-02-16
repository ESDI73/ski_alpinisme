// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_SkiAlpinisme/SkiAlpinismeGameMode.h"
#include "SkiAlpinismeTerrainQuery.h"
#include "SkiAlpinismeSurfaceData.h"
#include "SkiAlpinismeMountainProfile.h"
#include "Engine/World.h"
#include "ski_alpinisme.h"

ASkiAlpinismeGameMode::ASkiAlpinismeGameMode()
{
}

void ASkiAlpinismeGameMode::BeginPlay()
{
	Super::BeginPlay();

	// configure the terrain query subsystem
	USkiAlpinismeTerrainQuery* TerrainQuery = GetWorld()->GetSubsystem<USkiAlpinismeTerrainQuery>();
	if (!TerrainQuery)
	{
		UE_LOG(Logski_alpinisme, Error, TEXT("SkiAlpinismeTerrainQuery subsystem not found."));
		return;
	}

	// set the mountain profile
	if (MountainProfile)
	{
		TerrainQuery->SetMountainProfile(MountainProfile);
	}

	// register all surface data assets
	for (USkiAlpinismeSurfaceData* SurfaceData : SurfaceDataAssets)
	{
		if (SurfaceData)
		{
			TerrainQuery->RegisterSurfaceData(SurfaceData);
		}
	}

	UE_LOG(Logski_alpinisme, Log, TEXT("SkiAlpinisme terrain configured: %d surface data assets registered."),
		SurfaceDataAssets.Num());
}
