// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SkiAlpinismeTerrainTypes.h"
#include "NiagaraSystem.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "SkiAlpinismeSurfaceData.generated.h"

class USoundBase;

/**
 *  Data asset defining physical properties for a ski surface type.
 *  One asset should be created per ESkiSurfaceType.
 */
UCLASS(BlueprintType)
class USkiAlpinismeSurfaceData : public UDataAsset
{
	GENERATED_BODY()

public:

	/** The surface type this data asset describes */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Surface")
	ESkiSurfaceType SurfaceType = ESkiSurfaceType::Unknown;

	/** Physical material associated with this surface for landscape layer detection */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Surface")
	TSoftObjectPtr<UPhysicalMaterial> PhysicalMaterial;

	/** Friction coefficient for skiing on this surface (0 = frictionless, 1 = full friction) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Physics", meta=(ClampMin=0.0f, ClampMax=2.0f))
	float FrictionCoefficient = 0.5f;

	/** Maximum ski speed allowed on this surface in cm/s */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Physics", meta=(ClampMin=0.0f, Units="cm/s"))
	float MaxSpeed = 2000.0f;

	/** Braking deceleration when slowing down on this surface in cm/s^2 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Physics", meta=(ClampMin=0.0f, Units="cm/s^2"))
	float BrakingDeceleration = 1000.0f;

	/** Default snow depth for this surface type in centimeters */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Snow", meta=(ClampMin=0.0f, Units="cm"))
	float DefaultSnowDepth = 30.0f;

	/** Niagara particle effect to spawn under skis on this surface */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Effects")
	TSoftObjectPtr<UNiagaraSystem> SkiParticleEffect;

	/** Sound to play when skiing on this surface */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Effects")
	TSoftObjectPtr<USoundBase> SkiSound;

	/** Multiplier applied to avalanche risk calculations on this surface */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Avalanche", meta=(ClampMin=0.0f, ClampMax=5.0f))
	float AvalancheRiskMultiplier = 1.0f;
};
