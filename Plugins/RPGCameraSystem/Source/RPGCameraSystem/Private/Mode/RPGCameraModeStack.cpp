#include "Mode/RPGCameraModeStack.h"
#include "Mode/RPGCameraMode.h"
#include "Core/RPGCameraTagPriorityAsset.h"
#include "Engine/World.h"

FRPGCameraModeHandle URPGCameraModeStack::AllocateHandle()
{
	FRPGCameraModeHandle H;
	H.Id = NextHandleId++;
	return H;
}

int32 URPGCameraModeStack::FindByHandle(FRPGCameraModeHandle Handle)
{
	if (!Handle.IsValid()) return INDEX_NONE;
	for (int32 i = 0;i < Stack.Num(); i++)
	{
		if (Stack[i].Handle == Handle) return i;
	}
	return INDEX_NONE;
}

int32 URPGCameraModeStack::FindByTag(const FGameplayTag& Tag) const
{
	for (int32 i = 0; i < Stack.Num(); i++)
	{
		if (IsValid(Stack[i].Mode) && Stack[i].Mode->GetTag() == Tag) return i;
	}
	return INDEX_NONE;
}

FRPGCameraModeHandle URPGCameraModeStack::Push(URPGCameraMode* Mode)
{
	check(Mode && Mode->GetTag().IsValid());

	// ① 同 Tag 已在栈中 → 先 Pop 旧的，令其体面退场（不复用槽位）
	int32 ExistingIdx = FindByTag(Mode->GetTag());
	if (ExistingIdx != INDEX_NONE)
	{
		Pop(Stack[ExistingIdx].Handle);
	}

	// ② 从栈顶向栈底扫描，找插入位置
	int32 InsertIdx = Stack.Num();

	for (int32 i = Stack.Num() - 1; i >= 0; --i)
	{
		FRPGCameraStackEntry& B = Stack[i];
		if (!B.Mode) continue;

		const bool bHigher = Priority && Priority->IsHigher_L1(Mode->GetTag(), B.Mode->GetTag());
		const bool bOver = !bHigher && Mode->GetCanBlockTags().HasTag(B.Mode->GetTag());

		if (bHigher || bOver)
		{
			break;
		}
		else
		{
			InsertIdx = i;
		}
	}

	// ③ 新增一层
	FRPGCameraModeHandle NewHandle = AllocateHandle();
	FRPGCameraStackEntry NewEntry(Mode, NewHandle);
	InsertIdx = FMath::Clamp(InsertIdx, 0, Stack.Num());
	Stack.Insert(MoveTemp(NewEntry), InsertIdx);

	// 插在栈顶 → BeginBlendIn + OnActivate
	if (InsertIdx == Stack.Num() - 1)
	{
		Stack[InsertIdx].BeginBlendIn();
		if (InsertIdx > 0) 
			Stack[InsertIdx - 1].BeginBlendOut();
	}

	return Stack[InsertIdx].Handle;
}

void URPGCameraModeStack::Pop(FRPGCameraModeHandle Handle)
{
	// 先查 FadingOut：退场路径唯一，已在退场的条目不能被二次 Pop
	for (int32 i = FadingOutEntries.Num() - 1; i >= 0; --i)
	{
		if (FadingOutEntries[i].Handle == Handle) return;
	}

	const int32 Idx = Stack.IndexOfByPredicate([&](const FRPGCameraStackEntry& E) { return E.Handle == Handle; });
	if (Idx == INDEX_NONE) return;

	FRPGCameraStackEntry Entry(MoveTemp(Stack[Idx]));
	Stack.RemoveAt(Idx);

	const bool bWasControlling =
		(Entry.State == ERPGBlendState::Active || Entry.State == ERPGBlendState::BlendingIn);

	// 若退场的是控制中的栈顶，新栈顶接管
	if (bWasControlling && Idx == Stack.Num() && !Stack.IsEmpty())
	{
		Entry.BeginBlendOut();
		FadingOutEntries.Add(MoveTemp(Entry));
		FRPGCameraStackEntry& NewTop = Stack.Last();
		NewTop.BeginBlendIn();
	}
}

void URPGCameraModeStack::Update(float DT, const UWorld* World)
{
	LastDT = DT;

	// 推进逻辑栈混合
	for (FRPGCameraStackEntry& E : Stack)
	{
		E.TickBlend(DT);
	}

	// 推进退场队列
	for (int32 i = FadingOutEntries.Num() - 1; i >= 0; --i)
	{
		FadingOutEntries[i].TickBlend(DT);
		if (FadingOutEntries[i].State == ERPGBlendState::Dormant)
		{
			FadingOutEntries.RemoveAt(i);
		}
	}

	// 一次性模式自动退场，走 Pop
	for (int32 i = Stack.Num() - 1; i >= 0; --i)
	{
		if (Stack[i].Mode && Stack[i].Mode->IsOneShot() && Stack[i].Mode->IsFinished())
		{
			Pop(Stack[i].Handle);
		}
	}

	CachedPose = Compose(World);
}

FRPGCameraPose URPGCameraModeStack::Compose(const UWorld* World) const
{
	// 统计有效权重条目
	int32 ActiveCount = 0;
	for (const FRPGCameraStackEntry& E : Stack)
	{
		if (E.Weight > KINDA_SMALL_NUMBER) ++ActiveCount;
	}

	if (ActiveCount == 0) return FRPGCameraPose{};

	// 快速路径：稳定态只有栈顶在控制
	if (ActiveCount == 1)
	{
		for (const FRPGCameraStackEntry& E : Stack)
		{
			if (E.Weight > KINDA_SMALL_NUMBER && E.Mode)
			{
				return E.Mode->Evaluate(LastDT, World);
			}
		}
	}

	// 过渡期：逻辑栈 + FadingOut 条目加权混合。
	// 位移 / FOV 用归一化线性混合；旋转用增量式 Slerp（每项按 w/TotalW 的权重
	// 从当前累积值向该项插值），避免首项系数 0 把累积值清零。
	FRPGCameraPose Result{};
	float TotalW = 0.f;
	bool  bRotInit = false;

	auto Accumulate = [&](const FRPGCameraStackEntry& E, const bool bFinalize)
	{
		if (E.Weight < KINDA_SMALL_NUMBER || !E.Mode) return;
		const FRPGCameraPose P = E.Mode->Evaluate(LastDT, World);
		TotalW += E.Weight;

		Result.Position += P.Position * E.Weight;
		Result.FOV      += P.FOV * E.Weight;

		if (!bRotInit)
		{
			Result.Rotation = P.Rotation;
			bRotInit = true;
		}
		else if (TotalW > KINDA_SMALL_NUMBER)
		{
			Result.Rotation = FQuat::Slerp(Result.Rotation, P.Rotation, E.Weight / TotalW);
		}

		if (bFinalize && TotalW > KINDA_SMALL_NUMBER)
		{
			Result.Position /= TotalW;
			Result.FOV /= TotalW;
		}
	};

	for (int32 i = 0; i < Stack.Num(); ++i)          Accumulate(Stack[i], false);
	for (int32 i = 0; i < FadingOutEntries.Num(); ++i) Accumulate(FadingOutEntries[i], false);
	if (TotalW > KINDA_SMALL_NUMBER)
	{
		Result.Position /= TotalW;
		Result.FOV /= TotalW;
	}

	return Result;
}

FGameplayTag URPGCameraModeStack::GetActiveTag() const
{
	if (Stack.IsEmpty()) return FGameplayTag();
	for (int32 i = Stack.Num() - 1; i >= 0; --i)
	{
		if (Stack[i].Mode && Stack[i].Weight > KINDA_SMALL_NUMBER)
		{
			return Stack[i].Mode->GetTag();
		}
	}
	return FGameplayTag();
}

bool URPGCameraModeStack::IsModeActive(FGameplayTag Tag) const
{
	for (const FRPGCameraStackEntry& E : Stack)
	{
		if (E.Mode && E.Mode->GetTag() == Tag && E.Weight > KINDA_SMALL_NUMBER)
		{
			return true;
		}
	}
	return false;
}

URPGCameraMode* URPGCameraModeStack::GetTopMode() const
{
	if (Stack.IsEmpty()) return nullptr;
	for (int32 i = Stack.Num() - 1; i >= 0; --i)
	{
		if (Stack[i].Weight > KINDA_SMALL_NUMBER)
		{
			return Stack[i].Mode;
		}
	}
	return nullptr;
}

float URPGCameraModeStack::GetTopWeight() const
{
	return Stack.IsEmpty() ? 0.f : Stack.Last().Weight;
}

void URPGCameraModeStack::Clear()
{
	for (FRPGCameraStackEntry& E : Stack)
	{
		if (E.Mode) E.Mode->OnDeactivate();
	}
	for (FRPGCameraStackEntry& E : FadingOutEntries)
	{
		if (E.Mode) E.Mode->OnFullyBlendedOut();
	}
	Stack.Reset();
	FadingOutEntries.Reset();
	CachedPose = FRPGCameraPose{};
}

