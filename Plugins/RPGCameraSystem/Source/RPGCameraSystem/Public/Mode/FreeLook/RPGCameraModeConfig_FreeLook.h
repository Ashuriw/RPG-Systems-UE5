#pragma once

#include "Mode/RPGCameraModeConfig.h"
#include "RPGCameraModeConfig_FreeLook.generated.h"

UCLASS(BlueprintType)
class RPGCAMERASYSTEM_API URPGCameraModeConfig_FreeLook : public URPGCameraModeConfig
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere) FVector PivotOffset = FVector(0.f, 0.f, 0.f);
	UPROPERTY(EditAnywhere) float FollowInterpSpeed = 10.f;
	UPROPERTY(EditAnywhere) float FieldOfView = 90.f;
	UPROPERTY(EditAnywhere) float FollowDistance = 300.f;
	UPROPERTY(EditAnywhere) float PitchMin = -70.f;
	UPROPERTY(EditAnywhere) float PitchMax = 60.f;
	UPROPERTY(EditAnywhere) float RotationInterpSpeed = 15.f;

};