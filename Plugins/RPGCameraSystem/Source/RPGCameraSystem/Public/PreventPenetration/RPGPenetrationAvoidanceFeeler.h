#pragma once

#include "CoreMinimal.h"
#include "RPGPenetrationAvoidanceFeeler.generated.h"

/**
 * 探测器结构体，用于检测摄像机理想位置是否被遮挡
 */
USTRUCT()
struct FRPGPenetrationAvoidanceFeeler
{
	GENERATED_BODY()

	/** 侧探测器用，离主探测器方向的偏移 */
	UPROPERTY(EditAnywhere, Category = PenetrationAvoidanceFeeler)
	FRotator AdjustmentRot;

	/** 探测球的半径大小 */
	UPROPERTY(EditAnywhere, Category = PenetrationAvoidanceFeeler)
	float Extent;

	/** 每几帧探测一次 */
	UPROPERTY(EditAnywhere, Category = PenetrationAvoidanceFeeler)
	int32 TraceInterval;

	/** 下次探测还需要几帧（运行时缓存） */
	UPROPERTY(transient)
	int32 FramesUntilNextTrace;


	FRPGPenetrationAvoidanceFeeler()
		: AdjustmentRot(ForceInit)
		, Extent(0)
		, TraceInterval(0)
		, FramesUntilNextTrace(0)
	{
	}

	FRPGPenetrationAvoidanceFeeler(const FRotator& InAdjustmentRot,
		const float& InExtent,
		const int32& InTraceInterval = 0,
		const int32& InFramesUntilNextTrace = 0)
		: AdjustmentRot(InAdjustmentRot)
		, Extent(InExtent)
		, TraceInterval(InTraceInterval)
		, FramesUntilNextTrace(InFramesUntilNextTrace)
	{
	}
};