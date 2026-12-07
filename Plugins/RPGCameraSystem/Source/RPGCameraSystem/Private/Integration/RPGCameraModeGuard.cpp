#include "Integration/RPGCameraModeGuard.h"
#include "Integration/RPGCameraComponent.h"

void FRPGCameraModeGuard::Reset()
{
	if (Handle.IsValid())
	{
		if (URPGCameraComponent* Camera = CameraComp.Get())
		{
			Camera->PopMode(Handle);
		}
	}
	Handle.Reset();
}

FRPGCameraModeHandle FRPGCameraModeGuard::Release()
{
	FRPGCameraModeHandle H = Handle;
	Handle.Reset();
	return H;
}
