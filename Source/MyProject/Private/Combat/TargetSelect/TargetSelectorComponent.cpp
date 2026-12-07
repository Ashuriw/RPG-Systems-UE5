// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/TargetSelect/TargetSelectorComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/PrimitiveComponent.h"
#include "Interface/TargetableInterface.h"
#include "GameplayTagAssetInterface.h"

UTargetSelectorComponent::UTargetSelectorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

//====生命周期函数====
void UTargetSelectorComponent::BeginPlay()
{
	Super::BeginPlay();
	ResolveParams();

	// 创建检测球
	DetectionSphere = NewObject<USphereComponent>(GetOwner(), TEXT("TargetDetectionSphere"));
	DetectionSphere->RegisterComponent();
	DetectionSphere->AttachToComponent(
		GetOwner()->GetRootComponent(),
		FAttachmentTransformRules::KeepRelativeTransform);
	DetectionSphere->SetSphereRadius(ResolvedParams.SearchRadius);
	DetectionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	DetectionSphere->SetCollisionObjectType(ResolvedParams.DetectorChannel);
	DetectionSphere->SetGenerateOverlapEvents(true);

	DetectionSphere->OnComponentBeginOverlap.AddDynamic(
		this, &UTargetSelectorComponent::OnDetectionBeginOverlap);
	DetectionSphere->OnComponentEndOverlap.AddDynamic(
		this, &UTargetSelectorComponent::OnDetectionEndOverlap);

	InitialOverlapScan();
}

void UTargetSelectorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearTarget();
	OverrideTimerHandle.Invalidate();
	UnbindAllTargetDestruction();
	Super::EndPlay(EndPlayReason);
}

void UTargetSelectorComponent::TickComponent(float DeltaTime, ELevelTick TickType,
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

void UTargetSelectorComponent::InitialOverlapScan()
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
void UTargetSelectorComponent::OnDetectionBeginOverlap(
	UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{

	CachedCandidates.Add(OtherActor);
	BindTargetDestruction(OtherActor);

}

void UTargetSelectorComponent::OnDetectionEndOverlap(
	UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UnbindTargetDestruction(OtherActor);
	CachedCandidates.Remove(OtherActor);
}

void UTargetSelectorComponent::BindTargetDestruction(AActor* Target)
{
	if (!Target) return;

	Target->OnDestroyed.AddUniqueDynamic(
		this, &UTargetSelectorComponent::OnTargetDestroyed);
}

void UTargetSelectorComponent::UnbindAllTargetDestruction()
{
	for (auto& WeakActor : CachedCandidates)
	{
		if (AActor* Actor = WeakActor.Get())
		{
			UnbindTargetDestruction(Actor);
		}
	}
}

void UTargetSelectorComponent::UnbindTargetDestruction(AActor* Target)
{
	if (!Target) return;
	Target->OnDestroyed.RemoveDynamic(
		this, &UTargetSelectorComponent::OnTargetDestroyed);
}

void UTargetSelectorComponent::OnTargetDestroyed(AActor* DestroyedActor)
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
void UTargetSelectorComponent::ResolveParams()
{
	if (SelectionPreset)
	{
		SelectionPreset->ApplyToParams(ResolvedParams);
		ApplyOverrides(InlineOverrides);
	}
	else
	{
		ResolvedParams.SelectionMode = FTargetSelectionDefaults::DefaultMode;
		ResolvedParams.SearchRadius = FTargetSelectionDefaults::SearchRadius;
		ResolvedParams.MaxDistance = FTargetSelectionDefaults::MaxDistance;
		ResolvedParams.bRequireFOV = FTargetSelectionDefaults::bRequireFOV;
		ResolvedParams.FOVDegrees = FTargetSelectionDefaults::FOVDegrees;
		ResolvedParams.bRequireLOS = FTargetSelectionDefaults::bRequireLOS;
		ResolvedParams.LOSGraceTime = FTargetSelectionDefaults::LOSGraceTime;
		ResolvedParams.TraceChannel = FTargetSelectionDefaults::TraceChannel;
		ResolvedParams.DetectorChannel = FTargetSelectionDefaults::DetectorChannel;
		ResolvedParams.DistanceWeight = FTargetSelectionDefaults::DistanceWeight;
		ResolvedParams.AngleWeight = FTargetSelectionDefaults::AngleWeight;
		ResolvedParams.ThreatWeight = FTargetSelectionDefaults::ThreatWeight;
		ResolvedParams.MaxHistorySize = FTargetSelectionDefaults::MaxHistorySize;
		ResolvedParams.HistoryBonus = FTargetSelectionDefaults::HistoryBonus;
		ResolvedParams.HistoryDecayPerSecond = FTargetSelectionDefaults::HistoryDecayPerSecond;
		ApplyOverrides(InlineOverrides);
	}
}

void UTargetSelectorComponent::ApplyOverrides(const FTargetSelectionOverrides& Overrides)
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

	if (Overrides.TagOverrideMode == ETagOverrideMode::Replace)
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
void UTargetSelectorComponent::SetTarget(AActor* NewTarget)
{
	if (NewTarget == CurrentTarget) return;

	AActor* Old = CurrentTarget;

	if (Old && Old->Implements<UTargetableInterface>())
	{
		ITargetableInterface::Execute_OnDeselected(Old, Cast<APawn>(GetOwner()));
		UnbindTargetDestruction(Old);
	}

	CurrentTarget = NewTarget;

	if (NewTarget)
	{
		BindTargetDestruction(NewTarget);
		if (NewTarget->Implements<UTargetableInterface>())
			ITargetableInterface::Execute_OnSelected(NewTarget, Cast<APawn>(GetOwner()));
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

bool UTargetSelectorComponent::AcquireTarget()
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

void UTargetSelectorComponent::ClearTarget()
{
	SetTarget(nullptr);
}

//====辅助方法====
bool UTargetSelectorComponent::IsValidCandidate(AActor* Actor) const
{
	if (!Actor || !PassesBasicChecks(Actor)) return false;

	//检查LOS
	if (ResolvedParams.bRequireLOS)
	{
		FVector Start = GetOwner()->GetActorLocation();
		FVector End = ITargetableInterface::Execute_GetTargetPoint(Actor);
		FHitResult Hit;
		FCollisionQueryParams TraceParams;
		TraceParams.AddIgnoredActor(GetOwner());
		TraceParams.AddIgnoredActor(Actor);

		if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End,
			ResolvedParams.TraceChannel, TraceParams))
			if (Hit.GetActor() != Actor)
				return false;
	}

	//检查FOV
	if (ResolvedParams.bRequireFOV)
	{
		AActor* Owner = GetOwner();
		FVector Eye = Owner->GetActorLocation();
		FVector ToTarget = (ITargetableInterface::Execute_GetTargetPoint(Actor) - Eye).GetSafeNormal2D(); // 忽略高度差

		// 锁定系统优先使用摄像机方向运算
		FVector Forward = FVector::ForwardVector;
		if (APawn* Pawn = Cast<APawn>(Owner))
		{
			if (AController* C = Pawn->GetController())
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

bool UTargetSelectorComponent::PassesBasicChecks(AActor* Actor)const
{
	if (!Actor || Actor == GetOwner()) return false;

	if (ResolvedParams.TargetActorClasses.Num() > 0)
	{
		bool bMatch = false;
		for (auto& C : ResolvedParams.TargetActorClasses)
			if (Actor->IsA(C)) { bMatch = true; break; }
		if (!bMatch) return false;
	}

	//检查Tag
	IGameplayTagAssetInterface* TagIface = Cast<IGameplayTagAssetInterface>(Actor);
	if (TagIface)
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
				return false;
		}

		if (ResolvedParams.BlockedTargetTags.Num() > 0)
			if (ActorTags.HasAnyExact(ResolvedParams.BlockedTargetTags))
				return false;
	}
	else if (ResolvedParams.RequiredTargetTags.Num() > 0)
	{
		return false;
	}

	return true;
}

void UTargetSelectorComponent::GetValidCandidates(TSet<TWeakObjectPtr<AActor>>& OutResult) const
{
	OutResult.Empty();
	for (TWeakObjectPtr<AActor> Candidate : CachedCandidates)
	{
		if (AActor* A = Candidate.Get())
		{
			// 实时检测：LOS、FOV等
			if (IsValidCandidate(A))
			{
				OutResult.Add(A);
			}
		}
	}
}

AActor* UTargetSelectorComponent::ScoreAndPick(const TSet<TWeakObjectPtr<AActor>>& Candidates) const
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

float UTargetSelectorComponent::ScoreCandidate(AActor* Candidate) const
{
	if (!Candidate || !GetOwner()) return 0.f;

	FVector Origin = GetOwner()->GetActorLocation();
	FVector ToTarget = ITargetableInterface::Execute_GetTargetPoint(Candidate) - Origin;
	float Dist = ToTarget.Size();

	switch (ResolvedParams.SelectionMode)
	{
	case ETargetSelectionMode::AutoNearest:
		return -Dist;
	case ETargetSelectionMode::AutoAngle:
	{
		FVector ViewDir = FVector::ForwardVector;
		if (APawn* Pawn = Cast<APawn>(GetOwner()))
		{
			if (AController* Controller = Pawn->GetController<AController>())
			{
				ViewDir = Controller->GetControlRotation().Vector();
			}
			else
			{
				ViewDir = Pawn->GetActorForwardVector();
			}
		}
		float Angle = FMath::RadiansToDegrees(
			FMath::Acos(FVector::DotProduct(ViewDir, ToTarget.GetSafeNormal())));
		return -Angle;
	}
	default:
		FVector ViewDir = FVector::ForwardVector;
		if (APawn* Pawn = Cast<APawn>(GetOwner()))
		{
			if (AController* Ctrl = Pawn->GetController())
				ViewDir = Ctrl->GetControlRotation().Vector();
			else
				ViewDir = Pawn->GetActorForwardVector();
		}
		return -Dist * ResolvedParams.DistanceWeight
			- FMath::RadiansToDegrees(FMath::Acos(
				FVector::DotProduct(ViewDir, ToTarget.GetSafeNormal())))
			* ResolvedParams.AngleWeight;
	}
}

bool UTargetSelectorComponent::SwitchTarget(ETargetSwitchDirection Direction)
{
	if (!CurrentTarget) return false;

	TSet<TWeakObjectPtr<AActor>> Candidates;
	GetValidCandidates(Candidates);
	if (Candidates.Num() <= 1) return false;

	FVector Origin = GetOwner()->GetActorLocation();
	FVector CurDir = (ITargetableInterface::Execute_GetTargetPoint(CurrentTarget) - Origin).GetSafeNormal2D();

	AActor* Best = nullptr;
	float BestDot = -1.f;

	for (TWeakObjectPtr<AActor> Candidate : Candidates)
	{
		if (AActor* A = Candidate.Get())
		{
			if (A == CurrentTarget) continue;

			FVector Dir = (ITargetableInterface::Execute_GetTargetPoint(A) - Origin).GetSafeNormal2D();
			float CrossZ = FVector::CrossProduct(CurDir, Dir).Z;
			bool IsRight = CrossZ < 0.f;

			if ((Direction == ETargetSwitchDirection::Right && !IsRight) || (Direction == ETargetSwitchDirection::Left && IsRight))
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

bool UTargetSelectorComponent::ValidateCurrentTarget()
{
	if (!CurrentTarget) return false;

	if (!IsValid(CurrentTarget) || !PassesBasicChecks(CurrentTarget))
	{
		ClearTarget();
		return false;
	}

	//检查距离
	float Dist = FVector::Dist(GetOwner()->GetActorLocation(),
		ITargetableInterface::Execute_GetTargetPoint(CurrentTarget));
	if (Dist > ResolvedParams.MaxDistance)
	{
		ClearTarget();
		return false;
	}

	//检查LOS
	if (ResolvedParams.bRequireLOS)
	{
		FVector Origin = GetOwner()->GetActorLocation();
		FVector TargetPoint = ITargetableInterface::Execute_GetTargetPoint(CurrentTarget);
		FHitResult Hit;
		FCollisionQueryParams TraceParams;
		TraceParams.AddIgnoredActor(GetOwner());
		TraceParams.AddIgnoredActor(CurrentTarget);

		if (GetWorld()->LineTraceSingleByChannel(Hit, Origin, TargetPoint,
			ResolvedParams.TraceChannel, TraceParams))
		{
			if (Hit.GetActor() != CurrentTarget)  // ← 排除命中目标自身
			{
				LostSightTimer += GetWorld()->GetDeltaSeconds();
				if (LostSightTimer > ResolvedParams.LOSGraceTime)
				{
					ClearTarget();
					return false;
				}
			}
			else
			{
				LostSightTimer = 0.f;  // 视线打在目标身上，重置
			}
		}
		else
		{
			LostSightTimer = 0.f;
		}
	}
	return true;
}

float UTargetSelectorComponent::GetHistoryScore(AActor* Candidate) const
{
	if (!Candidate) return 0.f;
	float Now = GetWorld()->GetTimeSeconds();
	float Total = 0.f;

	for (const FTargetHistoryEntry& Entry : TargetHistory)
		if (Entry.Actor.Get() == Candidate)
		{
			float Age = Now - Entry.Timestamp;
			Total += FMath::Max(0.f, ResolvedParams.HistoryBonus
				- Age * ResolvedParams.HistoryDecayPerSecond);
		}
	return Total;
}

void UTargetSelectorComponent::RecordTargetSelection(AActor* Target)
{
	if (!Target) return;
	for (FTargetHistoryEntry& E : TargetHistory)
		if (E.Actor.Get() == Target)
		{
			E.Timestamp = GetWorld()->GetTimeSeconds();
			E.HitCount++;
			return;
		}

	FTargetHistoryEntry NewEntry;
	NewEntry.Actor = Target;
	NewEntry.Timestamp = GetWorld()->GetTimeSeconds();
	NewEntry.HitCount = 1;
	TargetHistory.Add(NewEntry);

	while (TargetHistory.Num() > ResolvedParams.MaxHistorySize)
		TargetHistory.RemoveAt(0);
}

void UTargetSelectorComponent::SetSelectionPreset(UTargetSelectionDataAsset* NewPreset)
{
	SelectionPreset = NewPreset;
	ResolveParams();
	ClearTarget();
}

void UTargetSelectorComponent::ApplyRuntimeOverride(
	const FTargetSelectionOverrides& TempOverride, float Duration)
{
	ApplyOverrides(TempOverride);
	GetWorld()->GetTimerManager().SetTimer(
		OverrideTimerHandle,
		FTimerDelegate::CreateUObject(this, &UTargetSelectorComponent::ResolveParams),
		Duration, false);
}

TArray<AActor*> UTargetSelectorComponent::GetAllCandidatesForBP() const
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

TSet<TWeakObjectPtr<AActor>> UTargetSelectorComponent::GetAllCandidates() const
{
	return CachedCandidates;
}