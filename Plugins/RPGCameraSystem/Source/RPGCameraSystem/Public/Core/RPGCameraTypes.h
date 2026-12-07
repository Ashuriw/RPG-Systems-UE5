#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "RPGCameraTypes.generated.h"


/**
 * 核心位姿数据类型：位置 + 旋转 + FOV
 * FOV 是位姿的自然组成部分，L1 输出完整 pose，L2 在此基础上做偏移或覆盖
 */
USTRUCT(BlueprintType)
struct RPGCAMERASYSTEM_API FRPGCameraPose
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Camera")
	FVector Position = FVector::ZeroVector;

	UPROPERTY(BlueprintReadWrite, Category = "Camera")
	FQuat Rotation = FQuat::Identity;

	UPROPERTY(BlueprintReadWrite, Category = "Camera")
	float FOV = 90.f;

	FRPGCameraPose() = default;
	FRPGCameraPose(const FVector& InPos, const FQuat& InRot, float InFOV)
		: Position(InPos), Rotation(InRot), FOV(InFOV) {}
};

/**
 * 镜头模式 Handle（RAII 友好，析构自动 Pop）
 */
USTRUCT(BlueprintType)
struct RPGCAMERASYSTEM_API FRPGCameraModeHandle
{
	GENERATED_BODY()

	UPROPERTY()
	int32 Id = INDEX_NONE;

	bool IsValid() const { return Id != INDEX_NONE; }
	void Reset() { Id = INDEX_NONE;}

	bool operator==(const FRPGCameraModeHandle& Other) const
	{
		return Id == Other.Id;
	}
	bool operator!=(const FRPGCameraModeHandle& Other) const { return !(*this == Other); }
};

/**
 * 混合状态枚举
 */
UENUM(BlueprintType)
enum class ERPGBlendState : uint8
{
	Dormant,
	BlendingIn,
	Active,
	BlendingOut
};

