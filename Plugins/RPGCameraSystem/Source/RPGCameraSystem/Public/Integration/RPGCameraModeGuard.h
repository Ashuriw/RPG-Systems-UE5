#pragma once

#include "CoreMinimal.h"
#include "Core/RPGCameraTypes.h"

class URPGCameraComponent;

/**
 * RAII 守卫：构造时持有 Handle，析构时自动 PopMode。
 * 移动语义支持，禁止拷贝。
 *
 * 用法：
 *   FRPGCameraModeGuard Guard(CameraComp->PushMode(ULockOnMode::StaticClass()));
 *   // 离开作用域自动 Pop
 */
struct RPGCAMERASYSTEM_API FRPGCameraModeGuard
{
	FRPGCameraModeGuard() = default;

	explicit FRPGCameraModeGuard(FRPGCameraModeHandle InHandle, URPGCameraComponent* InCameraComp = nullptr)
		: Handle(InHandle), CameraComp(InCameraComp)
	{}

	~FRPGCameraModeGuard() { Reset(); }

	// 移动
	FRPGCameraModeGuard(FRPGCameraModeGuard&& Other) noexcept
		: Handle(Other.Handle), CameraComp(Other.CameraComp)
	{
		Other.Handle.Reset();
	}

	FRPGCameraModeGuard& operator=(FRPGCameraModeGuard&& Other) noexcept
	{
		if (this != &Other)
		{
			Reset();
			Handle = Other.Handle;
			CameraComp = Other.CameraComp;
			Other.Handle.Reset();
		}
		return *this;
	}

	// 禁止拷贝
	FRPGCameraModeGuard(const FRPGCameraModeGuard&) = delete;
	FRPGCameraModeGuard& operator=(const FRPGCameraModeGuard&) = delete;

	/** 手动释放（析构时也会调用） */
	void Reset();

	/** 是否有效 */
	bool IsValid() const { return Handle.IsValid(); }

	/** 释放所有权（不 Pop） */
	FRPGCameraModeHandle Release();

private:
	FRPGCameraModeHandle Handle;
	TWeakObjectPtr<URPGCameraComponent> CameraComp;
};
