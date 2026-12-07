#include "RPGTargetSelectorComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Controller.h"
#include "Components/PrimitiveComponent.h"
#include "Interface/RPGTargetableInterface.h"
#include "GameplayTagAssetInterface.h"
#include "TimerManager.h"
#include "Strategy/RPGTargetScoreStrategy.h"

URPGTargetSelectorComponent::URPGTargetSelectorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

//====生命周期函数====
void URPGTargetSelectorComponent::BeginPlay()
{
	Super::BeginPlay();
	ResolveParams();

	// 创建检测球
	DetectionSphere = NewObject<USphereComponent>(GetOwner(), TEXT("RPGTargetDetectionSphere"));
	DetectionSphere->RegisterComponent();
	DetectionSphere->AttachToComponent(
		GetOwner()->GetRootComponent(),
		FAttachmentTransformRules::KeepRelativeTransform);
	DetectionSphere->SetSphereRadius(ResolvedParams.SearchRadius);
	DetectionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DetectionSphere->SetCollisionObjectType(ResolvedParams.DetectorChannel);
	DetectionSphere->SetGenerateOverlapEvents(true);

	DetectionSphere->OnComponentBeginOverlap.AddDynamic(
		this, &URPGTargetSelectorComponent::OnDetectionBeginOverlap);
	DetectionSphere->OnComponentEndOverlap.AddDynamic(
		this, &URPGTargetSelectorComponent::OnDetectionEndOverlap);

	InitialOverlapScan();
}

void URPGTargetSelectorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearTarget();
	OverrideTimerHandle.Invalidate();
	UnbindAllTargetDestruction();
	Super::EndPlay(EndPlayReason);
}

void URPGTargetSelectorComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bAutoAcquireOnTick)
	{
		if (!CurrentTarget)
			AcquireTarget();
	}
	ValidateCurrentTarget();
}

void URPGTargetSelectorComponent::InitialOverlapScan()
{
	if (!DetectionSphere || !GetWorld()) return;

	TArray<UPrimitiveComponent*> OverlappingComponents;
	DetectionSphere->GetOverlappingComponents(OverlappingComponents);

	for (UPrimitiveComponent* Comp : OverlappingComponents)
	{
		if (!Comp) continue;

		AActor* OwnerActor = Comp->GetOwner();
		if (!OwnerActor || OwnerActor == GetOwner()) continue;

		CachedCandidates.Add(OwnerActor);
		BindTargetDestruction(OwnerActor);
	}
}

//====事件回调====
void URPGTargetSelectorComponent::OnDetectionBeginOverlap(
	UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == GetOwner()) return;

	CachedCandidates.Add(OtherActor);
	BindTargetDestruction(OtherActor);
}

void URPGTargetSelectorComponent::OnDetectionEndOverlap(
	UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UnbindTargetDestruction(OtherActor);
	CachedCandidates.Remove(OtherActor);
}

void URPGTargetSelectorComponent::BindTargetDestruction(AActor* Target)
{
	if (!Target) return;

	Target->OnDestroyed.AddUniqueDynamic(
		this, &URPGTargetSelectorComponent::OnTargetDestroyed);
}

void URPGTargetSelectorComponent::UnbindAllTargetDestruction()
{
	for (auto& WeakActor : CachedCandidates)
	{
		if (AActor* Actor = WeakActor.Get())
		{
			UnbindTargetDestruction(Actor);
		}
	}
}

void URPGTargetSelectorComponent::UnbindTargetDestruction(AActor* Target)
{
	if (!Target) return;
	Target->OnDestroyed.RemoveDynamic(
		this, &URPGTargetSelectorComponent::OnTargetDestroyed);
}

void URPGTargetSelectorComponent::OnTargetDestroyed(AActor* DestroyedActor)
{
	// 1. 如果当前锁的就是它，清目标
	if (CurrentTarget == DestroyedActor)
	{
		AActor* Old = CurrentTarget;
		CurrentTarget = nullptr;
		// 不调 OnDeselected，直接广播
		OnTargetDeselected.Broadcast(Old);
		OnTargetSwitched.Broadcast(Old, nullptr);
		LostSightTimer = 0.f;
	}

	// 2. 从历史记录里移除
	for (int32 i = TargetHistory.Num() - 1; i >= 0; --i)
	{
		if (TargetHistory[i].Actor.Get() == DestroyedActor)
		{
			TargetHistory.RemoveAt(i);
		}
	}

	// 3. 从 Sphere 缓存里移除
	CachedCandidates.Remove(DestroyedActor);
}

//====参数解析====
void URPGTargetSelectorComponent::ResolveParams()
{
	if (SelectionPreset)
	{
		SelectionPreset->ApplyToParams(ResolvedParams);
		ApplyOverrides(InlineOverrides);
	}
	else
	{
		ResolvedParams.SelectionMode = FRPGTargetSelectionDefaults::DefaultMode;
		ResolvedParams.SearchRadius = FRPGTargetSelectionDefaults::SearchRadius;
		ResolvedParams.MaxDistance = FRPGTargetSelectionDefaults::MaxDistance;
		ResolvedParams.bRequireFOV = FRPGTargetSelectionDefaults::bRequireFOV;
		ResolvedParams.FOVDegrees = FRPGTargetSelectionDefaults::FOVDegrees;
		ResolvedParams.bRequireLOS = FRPGTargetSelectionDefaults::bRequireLOS;
		ResolvedParams.LOSGraceTime = FRPGTargetSelectionDefaults::LOSGraceTime;
		ResolvedParams.TraceChannel = FRPGTargetSelectionDefaults::TraceChannel;
		ResolvedParams.DetectorChannel = FRPGTargetSelectionDefaults::DetectorChannel;
		ResolvedParams.DistanceWeight = FRPGTargetSelectionDefaults::DistanceWeight;
		ResolvedParams.AngleWeight = FRPGTargetSelectionDefaults::AngleWeight;
		ResolvedParams.ThreatWeight = FRPGTargetSelectionDefaults::ThreatWeight;
		ResolvedParams.MaxHistorySize = FRPGTargetSelectionDefaults::MaxHistorySize;
		ResolvedParams.HistoryBonus = FRPGTargetSelectionDefaults::HistoryBonus;
		ResolvedParams.HistoryDecayPerSecond = FRPGTargetSelectionDefaults::HistoryDecayPerSecond;
		ApplyOverrides(InlineOverrides);
	}
}

void URPGTargetSelectorComponent::ApplyOverrides(const FRPGTargetSelectionOverrides& Overrides)
{
	if (Overrides.bOverride_SearchRadius)
		ResolvedParams.SearchRadius = Overrides.SearchRadius;
	if (Overrides.bOverride_MaxDistance)
		ResolvedParams.MaxDistance = Overrides.MaxDistance;
	if (Overrides.bOverride_bRequireFOV)
		ResolvedParams.bRequireFOV = Overrides.bRequireFOV;
	if (Overrides.bOverride_FOVDegrees)
		ResolvedParams.FOVDegrees = Overrides.FOVDegrees;
	if (Overrides.bOverride_bRequireLOS)
		ResolvedParams.bRequireLOS = Overrides.bRequireLOS;
	if (Overrides.bOverride_LOSGraceTime)
		ResolvedParams.LOSGraceTime = Overrides.LOSGraceTime;
	if (Overrides.bOverride_DistanceWeight)
		ResolvedParams.DistanceWeight = Overrides.DistanceWeight;
	if (Overrides.bOverride_AngleWeight)
		ResolvedParams.AngleWeight = Overrides.AngleWeight;
	if (Overrides.bOverride_ThreatWeight)
		ResolvedParams.ThreatWeight = Overrides.ThreatWeight;
	if (Overrides.bOverride_HistoryBonus)
		ResolvedParams.HistoryBonus = Overrides.HistoryBonus;

	if (Overrides.TagOverrideMode == ERPGTagOverrideMode::Replace)
	{
		ResolvedParams.RequiredTargetTags = Overrides.AdditionalRequiredTags;
		ResolvedParams.BlockedTargetTags = Overrides.AdditionalBlockedTags;
	}
	else
	{
		ResolvedParams.RequiredTargetTags.AppendTags(Overrides.AdditionalRequiredTags);
		ResolvedParams.BlockedTargetTags.AppendTags(Overrides.AdditionalBlockedTags);
	}
}

//====目标管理====
void URPGTargetSelectorComponent::SetTarget(AActor* NewTarget)
{
	if (NewTarget == CurrentTarget) return;

	AActor* Old = CurrentTarget;

	if (Old && Old->Implements<URPGTargetableInterface>())
	{
		IRPGTargetableInterface::Execute_OnDeselected(Old, Cast<APawn>(GetOwner()));
		UnbindTargetDestruction(Old);
	}

	CurrentTarget = NewTarget;

	if (NewTarget)
	{
		BindTargetDestruction(NewTarget);
		if (NewTarget->Implements<URPGTargetableInterface>())
			IRPGTargetableInterface::Execute_OnSelected(NewTarget, Cast<APawn>(GetOwner()));
		RecordTargetSelection(NewTarget);
		OnTargetSelected.Broadcast(NewTarget);
	}
	else
	{
		OnTargetDeselected.Broadcast(Old);
	}

	if (Old || NewTarget)
		OnTargetSwitched.Broadcast(Old, NewTarget);

	LostSightTimer = 0.f;
}

bool URPGTargetSelectorComponent::AcquireTarget()
{
	TSet<TWeakObjectPtr<AActor>> Candidates;
	GetValidCandidates(Candidates);
	if (Candidates.Num() == 0)
	{
		ClearTarget();
		return false;
	}

	AActor* Best = ScoreAndPick(Candidates);
	if (Best)
	{
		SetTarget(Best);
		return true;
	}
	return false;
}

void URPGTargetSelectorComponent::ClearTarget()
{
	SetTarget(nullptr);
}

//====辅助方法====
bool URPGTargetSelectorComponent::HasLineOfSight(const AActor* Actor, FVector TargetPoint) const
{
	if (!Actor || !GetWorld()) return false;

	FVector Start = GetOwner()->GetActorLocation();
	FHitResult Hit;
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(GetOwner());
	TraceParams.AddIgnoredActor(Actor);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, TargetPoint,
		ResolvedParams.TraceChannel, TraceParams))
	{
		// 只选到自己
		return Hit.GetActor() == Actor;
	}

	// 没选到
	return true;
}

bool URPGTargetSelectorComponent::IsValidCandidate(AActor* Actor) const
{
	if (!Actor || !PassesBasicChecks(Actor)) return false;

	// 检查 LOS
	if (ResolvedParams.bRequireLOS)
	{
		if (!HasLineOfSight(Actor, IRPGTargetableInterface::Execute_GetTargetPoint(Actor)))
			return false;
	}

	// 检查 FOV
	if (ResolvedParams.bRequireFOV)
	{
		AActor* Owner = GetOwner();
		FVector Eye = Owner->GetActorLocation();
		FVector ToTarget = (IRPGTargetableInterface::Execute_GetTargetPoint(Actor) - Eye).GetSafeNormal2D(); // 忽略高度差

		// 锁定系统优先使用摄像机方向运算
		FVector Forward = FVector::ForwardVector;
		if (const APawn* Pawn = Cast<APawn>(Owner))
		{
			if (const AController* C = Pawn->GetController())
			{
				Forward = C->GetControlRotation().Vector().GetSafeNormal2D();
			}
			else
			{
				Forward = Owner->GetActorForwardVector().GetSafeNormal2D();
			}
		}
		else
		{
			Forward = Owner->GetActorForwardVector().GetSafeNormal2D();
		}

		float Dot = FVector::DotProduct(Forward, ToTarget);
		float CosHalf = FMath::Cos(FMath::DegreesToRadians(ResolvedParams.FOVDegrees * 0.5f));

		if (Dot < CosHalf)
			return false;
	}

	return true;
}

bool URPGTargetSelectorComponent::PassesBasicChecks(AActor* Actor) const
{
	if (!Actor || Actor == GetOwner()) return false;

	if (ResolvedParams.TargetActorClasses.Num() > 0)
	{
		bool bMatch = false;
		for (auto& C : ResolvedParams.TargetActorClasses)
			if (Actor->IsA(C)) { bMatch = true; break; }
		if (!bMatch) return false;
	}

	// 检查 Tag
	if (const IGameplayTagAssetInterface* TagIface = Cast<IGameplayTagAssetInterface>(Actor))
	{
		FGameplayTagContainer ActorTags;
		TagIface->GetOwnedGameplayTags(ActorTags);

		if (ResolvedParams.RequiredTargetTags.Num() > 0)
		{
			if (ResolvedParams.bRequireAllTags)
			{
				if (!ActorTags.HasAllExact(ResolvedParams.RequiredTargetTags))
					return false;
			}
			else if (!ActorTags.HasAnyExact(ResolvedParams.RequiredTargetTags))
			{
				return false;
			}
		}

		if (ResolvedParams.BlockedTargetTags.Num() > 0)
			if (ActorTags.HasAnyExact(ResolvedParams.BlockedTargetTags))
				return false;
	}
	else if (ResolvedParams.RequiredTargetTags.Num() > 0)
	{
		// Actor has no tag interface but tags are required -> reject.
		return false;
	}

	return true;
}

void URPGTargetSelectorComponent::GetValidCandidates(TSet<TWeakObjectPtr<AActor>>& OutResult) const
{
	OutResult.Empty();
	for (TWeakObjectPtr<AActor> Candidate : CachedCandidates)
	{
		if (AActor* A = Candidate.Get())
		{
			// 实时检测：LOS、FOV 等
			if (IsValidCandidate(A))
			{
				OutResult.Add(A);
			}
		}
	}
}

AActor* URPGTargetSelectorComponent::ScoreAndPick(const TSet<TWeakObjectPtr<AActor>>& Candidates) const
{
	AActor* Best = nullptr;
	float BestScore = -BIG_NUMBER;

	for (TWeakObjectPtr<AActor> Candidate : Candidates)
	{
		if (AActor* A = Candidate.Get())
		{
			float Score = 0.f;

			if (ResolvedParams.ScoreStrategy)
				Score += ResolvedParams.ScoreStrategy->ScoreTarget(
					A, GetOwner(), ResolvedParams);
			else
				Score = ScoreCandidate(A);

			Score += GetHistoryScore(A);

			if (Score > BestScore)
			{
				BestScore = Score;
				Best = A;
			}
		}
	}
	return Best;
}

float URPGTargetSelectorComponent::ScoreCandidate(AActor* Candidate) const
{
	if (!Candidate || !GetOwner()) return 0.f;

	FVector Origin = GetOwner()->GetActorLocation();
	FVector ToTarget = IRPGTargetableInterface::Execute_GetTargetPoint(Candidate) - Origin;
	float Dist = ToTarget.Size();

	switch (ResolvedParams.SelectionMode)
	{
	case ERPGTargetSelectionMode::AutoNearest:
		return -Dist;
	case ERPGTargetSelectionMode::AutoAngle:
	{
		FVector ViewDir = FVector::ForwardVector;
		if (const APawn* Pawn = Cast<APawn>(GetOwner()))
		{
			if (const AController* Controller = Pawn->GetController())
			{
				ViewDir = Controller->GetControlRotation().Vector();
			}
			else
			{
				ViewDir = Pawn->GetActorForwardVector();
			}
		}
		float Angle = FMath::RadiansToDegrees(
			FMath::Acos(FMath::Clamp(FVector::DotProduct(ViewDir, ToTarget.GetSafeNormal()), -1.f, 1.f)));
		return -Angle;
	}
	case ERPGTargetSelectionMode::AutoThreat:
	{
		// Higher threat wins. Fall back to nearest as a tie-breaker.
		return IRPGTargetableInterface::Execute_GetThreatValue(Candidate) * ResolvedParams.ThreatWeight - Dist * 0.001f;
	}
	default:
	{
		FVector ViewDir = FVector::ForwardVector;
		if (const APawn* Pawn = Cast<APawn>(GetOwner()))
		{
			if (const AController* Ctrl = Pawn->GetController())
				ViewDir = Ctrl->GetControlRotation().Vector();
			else
				ViewDir = Pawn->GetActorForwardVector();
		}
		float Angle = FMath::RadiansToDegrees(FMath::Acos(
			FMath::Clamp(FVector::DotProduct(ViewDir, ToTarget.GetSafeNormal()), -1.f, 1.f)));
		return -Dist * ResolvedParams.DistanceWeight
			- Angle * ResolvedParams.AngleWeight
			+ IRPGTargetableInterface::Execute_GetThreatValue(Candidate) * ResolvedParams.ThreatWeight;
	}
	}
}

bool URPGTargetSelectorComponent::SwitchTarget(ERPGTargetSwitchDirection Direction)
{
	if (!CurrentTarget) return false;

	TSet<TWeakObjectPtr<AActor>> Candidates;
	GetValidCandidates(Candidates);
	if (Candidates.Num() <= 1) return false;

	FVector Origin = GetOwner()->GetActorLocation();
	FVector CurDir = (IRPGTargetableInterface::Execute_GetTargetPoint(CurrentTarget) - Origin).GetSafeNormal2D();

	AActor* Best = nullptr;
	float BestDot = -1.f;

	for (TWeakObjectPtr<AActor> Candidate : Candidates)
	{
		if (AActor* A = Candidate.Get())
		{
			if (A == CurrentTarget) continue;

			FVector Dir = (IRPGTargetableInterface::Execute_GetTargetPoint(A) - Origin).GetSafeNormal2D();
			float CrossZ = FVector::CrossProduct(CurDir, Dir).Z;
			bool IsRight = CrossZ < 0.f;

			if ((Direction == ERPGTargetSwitchDirection::Right && !IsRight) || (Direction == ERPGTargetSwitchDirection::Left && IsRight))
				continue;

			float Dot = FVector::DotProduct(CurDir, Dir);
			if (Dot > BestDot)
			{
				BestDot = Dot;
				Best = A;
			}
		}
	}

	if (Best)
	{
		SetTarget(Best);
		return true;
	}
	return false;
}

bool URPGTargetSelectorComponent::ValidateCurrentTarget()
{
	if (!CurrentTarget) return false;

	if (!IsValid(CurrentTarget) || !PassesBasicChecks(CurrentTarget))
	{
		ClearTarget();
		return false;
	}

	// 检查距离
	float Dist = FVector::Dist(GetOwner()->GetActorLocation(),
		IRPGTargetableInterface::Execute_GetTargetPoint(CurrentTarget));
	if (Dist > ResolvedParams.MaxDistance)
	{
		ClearTarget();
		return false;
	}

	// 检查 LOS
	if (ResolvedParams.bRequireLOS)
	{
		FVector TargetPoint = IRPGTargetableInterface::Execute_GetTargetPoint(CurrentTarget);
		if (!HasLineOfSight(CurrentTarget, TargetPoint))
		{
			// 视线被遮挡：进入宽限计时
			LostSightTimer += GetWorld()->GetDeltaSeconds();
			if (LostSightTimer > ResolvedParams.LOSGraceTime)
			{
				ClearTarget();
				return false;
			}
		}
		else
		{
			// 视线畅通，重置计时器
			LostSightTimer = 0.f;
		}
	}
	return true;
}

float URPGTargetSelectorComponent::GetHistoryScore(AActor* Candidate) const
{
	if (!Candidate || !GetWorld()) return 0.f;
	float Now = GetWorld()->GetTimeSeconds();
	float Total = 0.f;

	for (const FRPGTargetHistoryEntry& Entry : TargetHistory)
		if (Entry.Actor.Get() == Candidate)
		{
			float Age = Now - Entry.Timestamp;
			Total += FMath::Max(0.f, ResolvedParams.HistoryBonus
				- Age * ResolvedParams.HistoryDecayPerSecond);
		}
	return Total;
}

void URPGTargetSelectorComponent::RecordTargetSelection(AActor* Target)
{
	if (!Target || !GetWorld()) return;
	for (FRPGTargetHistoryEntry& E : TargetHistory)
		if (E.Actor.Get() == Target)
		{
			E.Timestamp = GetWorld()->GetTimeSeconds();
			E.HitCount++;
			return;
		}

	FRPGTargetHistoryEntry NewEntry;
	NewEntry.Actor = Target;
	NewEntry.Timestamp = GetWorld()->GetTimeSeconds();
	NewEntry.HitCount = 1;
	TargetHistory.Add(NewEntry);

	while (TargetHistory.Num() > ResolvedParams.MaxHistorySize)
		TargetHistory.RemoveAt(0);
}

void URPGTargetSelectorComponent::SetSelectionPreset(URPGTargetSelectionDataAsset* NewPreset)
{
	SelectionPreset = NewPreset;
	ResolveParams();
	ClearTarget();
}

void URPGTargetSelectorComponent::ApplyRuntimeOverride(
	const FRPGTargetSelectionOverrides& TempOverride, float Duration)
{
	ApplyOverrides(TempOverride);
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			OverrideTimerHandle,
			FTimerDelegate::CreateUObject(this, &URPGTargetSelectorComponent::ResolveParams),
			Duration, false);
	}
}

TArray<AActor*> URPGTargetSelectorComponent::GetAllCandidatesForBP() const
{
	TArray<AActor*> Result;
	TSet<TWeakObjectPtr<AActor>> Candidates;
	GetValidCandidates(Candidates);
	for (const auto WeakActor : Candidates)
	{
		if (AActor* Actor = WeakActor.Get())
		{
			Result.Add(Actor);
		}
	}
	return Result;
}

TSet<TWeakObjectPtr<AActor>> URPGTargetSelectorComponent::GetAllCandidates() const
{
	return CachedCandidates;
}
