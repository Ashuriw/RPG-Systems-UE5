#pragma once

#include "CoreMinimal.h"
#include "Core/RPGCameraTypes.h"
#include "RPGCameraMode.h"
#include "RPGCameraModeStack.generated.h"


class URPGCameraTagPriorityAsset;
class UWorld;

/**
 * 栈条目：Mode + 权重 + 混合状态
 */
USTRUCT()
struct RPGCAMERASYSTEM_API FRPGCameraStackEntry
{
	GENERATED_BODY()

	UPROPERTY()
	TObjectPtr<URPGCameraMode> Mode;
	float Weight = 0.f;
	float BlendTimer = 0.f;
	float BlendDuration = 0.3f;
	ERPGBlendState State = ERPGBlendState::Dormant;
	FRPGCameraModeHandle Handle;

	FRPGCameraStackEntry(URPGCameraMode* InMode, FRPGCameraModeHandle InHandle)
		: Mode(InMode)
		, BlendDuration(InMode ? InMode->GetBlendInTime() : 0.3f)
		, Handle(InHandle)
	{
	}

	FRPGCameraStackEntry() = default;

	FRPGCameraStackEntry(const FRPGCameraStackEntry&) = default;
	FRPGCameraStackEntry& operator=(const FRPGCameraStackEntry&) = default;

	FRPGCameraStackEntry(FRPGCameraStackEntry&&) noexcept = default;
	FRPGCameraStackEntry& operator=(FRPGCameraStackEntry&&) noexcept = default;

	void BeginBlendIn() { State = ERPGBlendState::BlendingIn;  BlendTimer = 0.f; if(Mode)Mode->OnActivate(); }
	void BeginBlendOut() { State = ERPGBlendState::BlendingOut; BlendTimer = 0.f; if(Mode)Mode->OnDeactivate(); }

	void TickBlend(float DT)
	{
		switch (State)
		{
		case ERPGBlendState::BlendingIn:
			BlendTimer += DT;
			Weight = FMath::SmoothStep(0.f, 1.f, BlendTimer / FMath::Max(BlendDuration, KINDA_SMALL_NUMBER));
			if (BlendTimer >= BlendDuration) {
				Weight = 1.f;
				State = ERPGBlendState::Active;
			}
			break;
		case ERPGBlendState::BlendingOut:
			BlendTimer += DT;
			Weight = FMath::Lerp(1.f, 0.f, FMath::SmoothStep(0.f, 1.f, BlendTimer / FMath::Max(BlendDuration, KINDA_SMALL_NUMBER)));
			if (BlendTimer >= BlendDuration) {
				Weight = 0.f;
				State = ERPGBlendState::Dormant;
				Mode->OnFullyBlendedOut();
			}
			break;
		default: break;
		}
	}

private:
	friend class URPGCameraModeStack;
};

/**
 * 镜头源栈
 */
UCLASS()
class RPGCAMERASYSTEM_API URPGCameraModeStack : public UObject
{
	GENERATED_BODY()

public:
	/** 初始化优先级资产引用 */
	void SetPriorityAsset(const URPGCameraTagPriorityAsset* InPriority) { Priority = InPriority; }

	/** Push 语义：新增一层。同 Tag 先 Pop 旧的，令其体面退场 */
	FRPGCameraModeHandle Push(URPGCameraMode* Mode);

	/** 唯一退场入口，BlendOut 只在此处启动 */
	void Pop(FRPGCameraModeHandle Handle);

	/** 每帧推进混合 + 合成 */
	void Update(float DT, const UWorld* World);

	/** 获取当前合成位姿 */
	const FRPGCameraPose& GetPose() const { return CachedPose; }

	/** 获取当前栈顶 Tag（无栈返回空） */
	FGameplayTag GetActiveTag() const;

	/** 查询某 Tag 是否在栈中活跃 */
	bool IsModeActive(FGameplayTag Tag) const;

	/** 获取当前栈顶 Mode */
	URPGCameraMode* GetTopMode() const;

	/** 当前栈顶权重（Override 过渡用） */
	float GetTopWeight() const;

	/** 清空所有条目（子系统关闭时调用） */
	void Clear();

	/** 条目在栈中的句柄（Remove 时定位用） */
	FRPGCameraModeHandle GetHandleOf(const FRPGCameraStackEntry& E) const { return E.Handle; }

	/** 调试/测试：按索引访问逻辑栈条目 */
	const FRPGCameraStackEntry* GetEntry(int32 Index) const
	{
		return Stack.IsValidIndex(Index) ? &Stack[Index] : nullptr;
	}

private:
	UPROPERTY(Transient)
	TObjectPtr<const URPGCameraTagPriorityAsset> Priority = nullptr;
	UPROPERTY(Transient)
	TArray<FRPGCameraStackEntry> Stack;
	UPROPERTY(Transient)
	TArray<FRPGCameraStackEntry> FadingOutEntries;
	FRPGCameraPose CachedPose;
	float LastDT = 0.f;
	int32 NextHandleId = 1;
	int32 NextSerial = 1;

	FRPGCameraModeHandle AllocateHandle();
	int32 FindByHandle(FRPGCameraModeHandle Handle);
	int32 FindByTag(const FGameplayTag& Tag) const;

	/** 合成：稳定态快速路径 + 过渡期加权混合 */
	FRPGCameraPose Compose(const UWorld* World) const;
};

