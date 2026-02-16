// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SkiAlpinismeGameMode.generated.h"

class USkiAlpinismeMountainProfile;
class USkiAlpinismeSurfaceData;

/**
 *  GameMode for the ski alpinisme variant.
 *  Configures the terrain subsystem with mountain profile and surface data on BeginPlay.
 *  Abstract: designers should create a Blueprint subclass.
 */
UCLASS(abstract)
class ASkiAlpinismeGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** Constructor */
	ASkiAlpinismeGameMode();

protected:

	/** Mountain profile data asset to configure the terrain subsystem with */
	UPROPERTY(EditAnywhere, Category="Terrain")
	TObjectPtr<USkiAlpinismeMountainProfile> MountainProfile;

	/** Surface data assets to register with the terrain subsystem */
	UPROPERTY(EditAnywhere, Category="Terrain")
	TArray<TObjectPtr<USkiAlpinismeSurfaceData>> SurfaceDataAssets;

protected:

	/** Initialization: configures terrain subsystem */
	virtual void BeginPlay() override;
};
