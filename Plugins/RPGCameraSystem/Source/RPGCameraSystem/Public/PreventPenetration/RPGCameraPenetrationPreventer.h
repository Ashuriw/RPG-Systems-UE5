#pragma once

#include "CoreMinimal.h"
#include "RPGPenetrationAvoidanceFeeler.h"
#include "GameFramework/Actor.h"
#include "Core/RPGCameraTypes.h"
#include "RPGCameraPenetrationPreventer.generated.h"


UCLASS(BlueprintType)
class URPGCameraPenetrationPreventer : public UObject
{
	GENERATED_BODY()

public:
	URPGCameraPenetrationPreventer()
		: AimLineToDesiredPosBlockedPct(1.f) {
	}

	//==== 接口 ====
	/** 选定避障的目标*/
	void UpdatePreventPenetration(float DeltaTime, FRPGCameraPose& OutPose);

	//==== 配置 ====
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	float PenetrationBlendInTime = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	float PenetrationBlendOutTime = 0.15f;

	/** 是否开启避障 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	bool bPreventPenetration = true;

	/** 是否开启预测避障，可以平滑表现，防止撞墙硬切 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	bool bDoPredictiveAvoidance = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	float CollisionPushOutDistance = 2.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collision")
	float ReportPenetrationPercent = 0.f;

	/**
	 * 探测器数组，按顺序扫描，检测碰撞。
	 * Index: 0  : 主探测器，检测摄像机理想位置是否被遮挡（有的话说明摄像机已经被挡了，直接硬切）
	 * Index: 1+ : 侧探测器，用于检测摄像机理想位置的周围（如上下左右）是否存在遮挡（有的话说明摄像机即将被挡，走插值）
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Collision")
	TArray<FRPGPenetrationAvoidanceFeeler> PenetrationAvoidanceFeelers;

protected:
	UPROPERTY(Transient)
	float AimLineToDesiredPosBlockedPct;

	/** 实际避障函数*/
	void PreventCameraPenetration(class AActor const& ViewTarget, FVector const& SafeLoc, FVector& CameraLoc, float const& DeltaTime, float& DistBlockedPct, bool bSingleRayOnly);

	AActor* GetTargetActor() const;
};

