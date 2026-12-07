#include "Core/RPGCameraTagPriorityAsset.h"
#include "ScopedTransaction.h"


void URPGCameraTagPriorityAsset::FRPGRankTable::Build(const TArray<URPGCameraPriorityTagNode*>& Roots)
{
	Index.Reset();

	int Idx = 0;
	TFunction<void(const TArray<URPGCameraPriorityTagNode*>&)> Flatten =
		[&](const TArray<URPGCameraPriorityTagNode*>& Nodes)
		{
			if (Nodes.Num() == 0) return;
			for (const URPGCameraPriorityTagNode* N : Nodes)
			{
				if (!IsValid(N)) continue;
				if (N->Tag.IsValid())
				{
					Index.Add(N->Tag, Idx++);
				}
				Flatten(N->Children);
			}
		};

	Flatten(Roots);
}

void URPGCameraTagPriorityAsset::RebuildCache()
{
	L1Table.Build(L1RootChildren);
}

bool URPGCameraTagPriorityAsset::IsHigher_L1(const FGameplayTag& A, const FGameplayTag& B) const
{
	return L1Table.IsHigher(A, B);
}



int32 URPGCameraTagPriorityAsset::GetRank_L1(const FGameplayTag& Tag) const
{
	return L1Table.Index.FindRef(Tag, -1);
}


void URPGCameraTagPriorityAsset::PostLoad()
{
	Super::PostLoad();
	RebuildCache();
}

#if WITH_EDITOR
void URPGCameraTagPriorityAsset::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	RebuildCache();
}

void URPGCameraTagPriorityAsset::Validate() const
{
	CheckDuplicates(L1RootChildren, TEXT("L1"));
}

void URPGCameraTagPriorityAsset::CheckDuplicates(const TArray<URPGCameraPriorityTagNode*>& Nodes, const FString& TreeName) const
{
	// 检查重复 Tag
	TSet<FGameplayTag> Seen;

	for (const URPGCameraPriorityTagNode* N : Nodes)
	{
		if (N->Tag.IsValid())
		{
			if (Seen.Contains(N->Tag))
			{
				UE_LOG(LogTemp, Error, TEXT("[RPGCamera] Duplicate tag '%s' in %s tree"), *N->Tag.ToString(), *TreeName);
			}
			Seen.Add(N->Tag);
		}
		CheckDuplicates(N->Children, TreeName);
	}
}
#endif


