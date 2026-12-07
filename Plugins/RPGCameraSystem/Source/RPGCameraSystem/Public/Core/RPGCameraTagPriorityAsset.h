#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "RPGCameraTagPriorityAsset.generated.h"

/**
 * 优先级树节点：Tag + 子节点数组
 * 父子关系：子节点天然强于父节点（更具体）
 * 同父兄弟：数组下标越大越强
 */
UCLASS(BlueprintType, EditInlineNew)
class URPGCameraPriorityTagNode : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Node", meta = (Categories = "Camera"))
	FGameplayTag Tag;

	/** 子节点；数组下标即同父下的优先级，越大越强 */
	UPROPERTY(EditAnywhere, Instanced,Category = "Node")
	TArray<URPGCameraPriorityTagNode*> Children;

};

/**
 * 优先级资产：
 * 前序展开后查下标，等价于"最近公共祖先 + 分歧层兄弟下标"
 */
UCLASS(BlueprintType)
class  URPGCameraTagPriorityAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	/** 根节点下的子节点列表（根隐式为 Camera 父级） */
	UPROPERTY(EditAnywhere, Instanced,Category = "Priority")
	TArray<URPGCameraPriorityTagNode*> L1RootChildren;

	/** L1 比较：A 是否强于 B */
	bool IsHigher_L1(const FGameplayTag& A, const FGameplayTag& B) const;


	/** 获取 L1 rank（调试用） */
	int32 GetRank_L1(const FGameplayTag& Tag) const;


	/** 重建运行时缓存 */
	void RebuildCache();

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	void Validate() const;
	void CheckDuplicates(const TArray<URPGCameraPriorityTagNode*>& Roots, const FString& TreeName) const;
#endif

	virtual void PostLoad() override;

private:
	struct FRPGRankTable
	{
		TMap<FGameplayTag, int32> Index;    // Tag → rank 映射

		bool IsHigher(const FGameplayTag& A, const FGameplayTag& B) const
		{
			return Index.FindRef(A, -1) > Index.FindRef(B, -1);
		}

		void Build(const TArray<URPGCameraPriorityTagNode*>& Roots);
	};

	FRPGRankTable L1Table;
};
