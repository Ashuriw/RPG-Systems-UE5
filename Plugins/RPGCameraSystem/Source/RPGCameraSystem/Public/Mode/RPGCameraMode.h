#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Core/RPGCameraTypes.h"
#include "RPGCameraModeConfig.h"
#include "RPGCameraMode.generated.h"


class URPGCameraComponent;

/**
 * 镜头模式基类（逻辑，持有 Config）
 * 子类自行从 World 获取业务数据，返回含 FOV 的完整位姿。
 * 系统不提供任何业务数据通道。
 */
UCLASS(MinimalAPI, Abstract, NotBlueprintable)
class URPGCameraMode : public UObject
{
	GENERATED_BODY()

public:
	// ==== 配置 ====
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Config")
	TObjectPtr<URPGCameraModeConfig> Config;

	// ==== 核心接口 ====
	/** 子类实现：自行获取业务数据，返回含 FOV 的完整位姿 */
	RPGCAMERASYSTEM_API virtual FRPGCameraPose Evaluate(float DeltaTime, const UWorld* World) const { return FRPGCameraPose(); }

	/** 一次性模式是否已播完（子类 override） */
	RPGCAMERASYSTEM_API virtual bool IsFinished() const { return false; }

	RPGCAMERASYSTEM_API virtual bool VerifyConfig() const { return false; }

	// ====生命周期 ====
	RPGCAMERASYSTEM_API virtual void OnActivate();
	RPGCAMERASYSTEM_API virtual void OnDeactivate() {}
	RPGCAMERASYSTEM_API virtual void OnFullyBlendedOut() {}

	// ==== 查询接口（主要给子类使用）====
	RPGCAMERASYSTEM_API URPGCameraComponent* GetRPGCameraComponent() const;
	RPGCAMERASYSTEM_API UWorld* GetWorld() const;
	RPGCAMERASYSTEM_API AActor* GetTargetActor() const;
protected:
	RPGCAMERASYSTEM_API virtual FVector GetPivotLocation() const;
	RPGCAMERASYSTEM_API virtual FRotator GetPivotRotation() const;

public:
	// ==== 仲裁信息代理（供栈使用，避免栈直接依赖 Config 子类）====

	virtual const FGameplayTag& GetTag() const
	{
		check(Config);
		return Config->PrimaryTag;
	}

	virtual const FGameplayTagContainer& GetCanBlockTags() const
	{
		check(Config);
		return Config->CanBlockTags;
	}

	virtual float GetBlendInTime() const { return Config ? Config->BlendInTime : 0.3f; }
	virtual float GetBlendOutTime() const { return Config ? Config->BlendOutTime : 0.3f; }
	bool IsOneShot() const { return Config && Config->bFinishAndPop; }

};

