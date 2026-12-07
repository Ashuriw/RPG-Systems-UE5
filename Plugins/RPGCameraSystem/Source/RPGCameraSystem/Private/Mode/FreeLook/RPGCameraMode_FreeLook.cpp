// Fill out your copyright notice in the Description page of Project Settings.


#include "Mode/FreeLook/RPGCameraMode_FreeLook.h"
#include "Mode/FreeLook/RPGCameraModeConfig_FreeLook.h"


bool URPGCameraMode_FreeLook::VerifyConfig() const
{
    if (!Config) return false;
    if (!Config->IsA<URPGCameraModeConfig_FreeLook>()) return false;
    return true;
}

FRPGCameraPose URPGCameraMode_FreeLook::Evaluate(float DeltaTime, const UWorld* World) const
{
    FRPGCameraPose Pose;
    UpdateCaches();
	if (!CachedPawn.IsValid() || !CachedConfig.IsValid()) return Pose;

	FVector ViewLocation = GetPivotLocation() + CachedConfig->PivotOffset;
	FRotator ViewRotation = CachedPawn->GetControlRotation();

	FVector Offset = ViewRotation.Vector() * -CachedConfig->FollowDistance;
    Pose.Position = ViewLocation + Offset;
    Pose.Rotation = ViewRotation.Quaternion();
    Pose.FOV = CachedConfig->FieldOfView;

    return Pose;
}

void URPGCameraMode_FreeLook::OnActivate()
{
    Super::OnActivate();

}

void URPGCameraMode_FreeLook::UpdateCaches() const
{
    if (!CachedPawn.IsValid())
    {
		AActor* TargetActor = GetTargetActor();
		CachedPawn = CastChecked<APawn>(TargetActor);
    }
    if(!CachedConfig.IsValid())
    {
        CachedConfig = CastChecked<URPGCameraModeConfig_FreeLook>(Config);
	}
}