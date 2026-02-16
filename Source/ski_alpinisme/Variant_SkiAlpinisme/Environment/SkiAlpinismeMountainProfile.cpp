// Copyright Epic Games, Inc. All Rights Reserved.


#include "SkiAlpinismeMountainProfile.h"

EMountainZone USkiAlpinismeMountainProfile::GetZoneForAltitude(float Altitude) const
{
	const FMountainZoneDefinition* ZoneDef = GetZoneDefinitionForAltitude(Altitude);
	return ZoneDef ? ZoneDef->Zone : EMountainZone::Valley;
}

float USkiAlpinismeMountainProfile::GetTemperatureAtAltitude(float Altitude) const
{
	const FMountainZoneDefinition* ZoneDef = GetZoneDefinitionForAltitude(Altitude);

	if (!ZoneDef)
	{
		return 15.0f;
	}

	// calculate temperature drop from zone base using lapse rate
	// lapse rate is per 100m (10000 cm in UE units)
	const float AltitudeAboveZoneBase = FMath::Max(0.0f, Altitude - ZoneDef->MinAltitude);
	const float TemperatureDrop = (AltitudeAboveZoneBase / 10000.0f) * TemperatureLapseRate;

	return ZoneDef->BaseTemperature - TemperatureDrop;
}

const FMountainZoneDefinition* USkiAlpinismeMountainProfile::GetZoneDefinitionForAltitude(float Altitude) const
{
	if (Zones.Num() == 0)
	{
		return nullptr;
	}

	// zones are sorted from lowest to highest altitude
	// find the highest zone whose MinAltitude is <= the queried altitude
	const FMountainZoneDefinition* Result = &Zones[0];

	for (const FMountainZoneDefinition& ZoneDef : Zones)
	{
		if (Altitude >= ZoneDef.MinAltitude)
		{
			Result = &ZoneDef;
		}
		else
		{
			break;
		}
	}

	return Result;
}
