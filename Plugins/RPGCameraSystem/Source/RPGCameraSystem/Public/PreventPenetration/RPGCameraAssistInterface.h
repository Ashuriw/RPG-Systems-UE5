// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "RPGCameraAssistInterface.generated.h"

/** */
UINTERFACE(BlueprintType)
class RPGCAMERASYSTEM_API URPGCameraAssistInterface : public UInterface
{
	GENERATED_BODY()
};

class RPGCAMERASYSTEM_API IRPGCameraAssistInterface
{
	GENERATED_BODY()

public:
	/**
	 * 返回所有允许相机穿透的Actor
	 */
	virtual void GetIgnoredActorsForCameraPentration(TArray<const AActor*>& OutActorsAllowPenetration) const {}

	/**
	 * 返回实际进行相机穿透检测的Actor
	 */
	virtual TOptional<AActor*> GetCameraPreventPenetrationTarget() const
	{
		return TOptional<AActor*>();
	}

	/** 监听相机避障的事件 */
	virtual void OnCameraPenetratingTarget() {}
};
