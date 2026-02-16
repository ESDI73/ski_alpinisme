// Copyright Epic Games, Inc. All Rights Reserved.


#include "SkiAlpinismeTerrainQuery.h"
#include "SkiAlpinismeSurfaceData.h"
#include "SkiAlpinismeMountainProfile.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY(LogSkiAlpinismeTerrain);

void USkiAlpinismeTerrainQuery::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UE_LOG(LogSkiAlpinismeTerrain, Log, TEXT("SkiAlpinismeTerrainQuery subsystem initialized."));
}

FTerrainQueryResult USkiAlpinismeTerrainQuery::QueryTerrain(const FVector& Location) const
{
	FTerrainQueryResult Result;

	FHitResult Hit;
	if (!TraceDown(Location, Hit))
	{
		return Result;
	}

	Result.bIsValid = true;

	// altitude is the Z of the impact point
	Result.Altitude = Hit.ImpactPoint.Z;

	// surface normal
	Result.SurfaceNormal = Hit.ImpactNormal;

	// slope angle: angle between surface normal and world up
	const float DotProduct = FVector::DotProduct(Hit.ImpactNormal, FVector::UpVector);
	Result.SlopeAngle = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(DotProduct, -1.0f, 1.0f)));

	// slope direction: project gravity onto the surface plane to get the downhill direction
	const FVector GravityDir = FVector(0.0f, 0.0f, -1.0f);
	Result.SlopeDirection = FVector::VectorPlaneProject(GravityDir, Hit.ImpactNormal);
	if (!Result.SlopeDirection.IsNearlyZero())
	{
		Result.SlopeDirection.Normalize();
	}

	// surface type from physical material
	Result.SurfaceType = ResolveSurfaceType(Hit.PhysMaterial.Get());

	// snow depth from surface data
	if (const USkiAlpinismeSurfaceData* SurfData = GetSurfaceDataForType(Result.SurfaceType))
	{
		Result.SnowDepth = SurfData->DefaultSnowDepth;
	}

	// mountain zone from profile
	if (MountainProfile)
	{
		Result.MountainZone = MountainProfile->GetZoneForAltitude(Result.Altitude);
	}

	return Result;
}

float USkiAlpinismeTerrainQuery::GetSlopeAngle(const FVector& Location) const
{
	FHitResult Hit;
	if (!TraceDown(Location, Hit))
	{
		return 0.0f;
	}

	const float DotProduct = FVector::DotProduct(Hit.ImpactNormal, FVector::UpVector);
	return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(DotProduct, -1.0f, 1.0f)));
}

float USkiAlpinismeTerrainQuery::GetAltitude(const FVector& Location) const
{
	FHitResult Hit;
	if (!TraceDown(Location, Hit))
	{
		return Location.Z;
	}

	return Hit.ImpactPoint.Z;
}

ESkiSurfaceType USkiAlpinismeTerrainQuery::GetSurfaceType(const FVector& Location) const
{
	FHitResult Hit;
	if (!TraceDown(Location, Hit))
	{
		return ESkiSurfaceType::Unknown;
	}

	return ResolveSurfaceType(Hit.PhysMaterial.Get());
}

void USkiAlpinismeTerrainQuery::SetMountainProfile(USkiAlpinismeMountainProfile* InProfile)
{
	MountainProfile = InProfile;

	if (InProfile)
	{
		UE_LOG(LogSkiAlpinismeTerrain, Log, TEXT("Mountain profile set: %s"), *InProfile->MountainName.ToString());
	}
}

void USkiAlpinismeTerrainQuery::RegisterSurfaceData(USkiAlpinismeSurfaceData* InSurfaceData)
{
	if (!InSurfaceData)
	{
		return;
	}

	// register in the surface data map by type
	SurfaceDataMap.Add(InSurfaceData->SurfaceType, InSurfaceData);

	// register in the physical material lookup map
	if (UPhysicalMaterial* PhysMat = InSurfaceData->PhysicalMaterial.LoadSynchronous())
	{
		PhysicalMaterialMap.Add(PhysMat, InSurfaceData->SurfaceType);

		UE_LOG(LogSkiAlpinismeTerrain, Log, TEXT("Registered surface data: %s -> %s"),
			*PhysMat->GetName(), *UEnum::GetValueAsString(InSurfaceData->SurfaceType));
	}
}

USkiAlpinismeSurfaceData* USkiAlpinismeTerrainQuery::GetSurfaceDataForType(ESkiSurfaceType SurfaceType) const
{
	const TObjectPtr<USkiAlpinismeSurfaceData>* Found = SurfaceDataMap.Find(SurfaceType);
	return Found ? *Found : nullptr;
}

bool USkiAlpinismeTerrainQuery::TraceDown(const FVector& Location, FHitResult& OutHit) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const FVector Start = Location;
	const FVector End = Location - FVector(0.0f, 0.0f, TraceDistance);

	FCollisionQueryParams QueryParams;
	QueryParams.bReturnPhysicalMaterial = true;

	return World->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, QueryParams);
}

ESkiSurfaceType USkiAlpinismeTerrainQuery::ResolveSurfaceType(const UPhysicalMaterial* Material) const
{
	if (!Material)
	{
		return ESkiSurfaceType::Unknown;
	}

	const ESkiSurfaceType* Found = PhysicalMaterialMap.Find(TWeakObjectPtr<UPhysicalMaterial>(const_cast<UPhysicalMaterial*>(Material)));
	return Found ? *Found : ESkiSurfaceType::Unknown;
}
