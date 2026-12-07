// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Mode/RPGCameraMode.h"
#include "RPGCameraMode_FreeLook.generated.h"

class URPGCameraModeConfig_FreeLook;

/**
 * 
 */
UCLASS(EditInlineNew)
class RPGCAMERASYSTEM_API URPGCameraMode_FreeLook : public URPGCameraMode
{
	GENERATED_BODY()
	
public:
	virtual bool VerifyConfig() const override;
    virtual FRPGCameraPose Evaluate(float DeltaTime, const UWorld* World) const override;
	virtual void OnActivate() override;

private:
    mutable TWeakObjectPtr<APawn> CachedPawn;
	mutable TWeakObjectPtr<URPGCameraModeConfig_FreeLook> CachedConfig;

	void UpdateCaches() const;
};
