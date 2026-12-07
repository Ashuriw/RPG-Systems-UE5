#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/RPGTargetSelectionParams.h"
#include "Data/RPGTargetSelectionDataAsset.h"
#include "Data/RPGTargetSelectionOverrides.h"
#include "RPGTargetSelectorComponent.generated.h"

class USphereComponent;
class URPGTargetSelectionDataAsset;
struct FHitResult;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRPGTargetChangedDelegate, AActor*, NewTarget);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRPGTargetSwitchedDelegate, AActor*, OldTarget, AActor*, NewTarget);

/**
 * 目标选择组件，赋给Pawn可以选中Targetable目标的能力
 */
UCLASS(ClassGroup = ("RPG|TargetSelection"), meta = (BlueprintSpawnableComponent,
	DisplayName = "RPG Target Selector"))
class RPGTARGETSELECTION_API URPGTargetSelectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URPGTargetSelectorComponent();

	// ==== 配置 ====
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPGTargetSelector|Preset")
	TObjectPtr<URPGTargetSelectionDataAsset> SelectionPreset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPGTargetSelector|Overrides",
		meta = (EditCondition = "SelectionPreset != nullptr", EditConditionHides))
	FRPGTargetSelectionOverrides InlineOverrides;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "RPGTargetSelector")
	bool bAutoAcquireOnTick = false;

	// ==== 状态 ====
	UPROPERTY(BlueprintReadOnly, Category = "RPGTargetSelector")
	TObjectPtr<AActor> CurrentTarget;

	UPROPERTY(BlueprintReadOnly, Category = "RPGTargetSelector")
	FRPGTargetSelectionParams ResolvedParams;

	UPROPERTY(BlueprintAssignable, Category = "RPGTargetSelector")
	FRPGTargetChangedDelegate OnTargetSelected;

	UPROPERTY(BlueprintAssignable, Category = "RPGTargetSelector")
	FRPGTargetChangedDelegate OnTargetDeselected;

	UPROPERTY(BlueprintAssignable, Category = "RPGTargetSelector")
	FRPGTargetSwitchedDelegate OnTargetSwitched;

	// ==== API ====
	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	void SetTarget(AActor* NewTarget);

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	bool AcquireTarget();

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	void ClearTarget();

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	bool SwitchTarget(ERPGTargetSwitchDirection Direction);

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	TArray<AActor*> GetAllCandidatesForBP() const;

	TSet<TWeakObjectPtr<AActor>> GetAllCandidates() const;

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	bool ValidateCurrentTarget();

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	void SetSelectionPreset(URPGTargetSelectionDataAsset* NewPreset);

	UFUNCTION(BlueprintCallable, Category = "RPGTargetSelector")
	void ApplyRuntimeOverride(const FRPGTargetSelectionOverrides& TempOverride, float Duration);

	UFUNCTION(BlueprintPure, Category = "RPGTargetSelector")
	bool HasTarget() const { return IsValid(CurrentTarget); }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY()
	TSet<TWeakObjectPtr<AActor>> CachedCandidates;

	UPROPERTY()
	TObjectPtr<USphereComponent> DetectionSphere;

	UFUNCTION()
	void OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void GetValidCandidates(TSet<TWeakObjectPtr<AActor>>& OutResult) const;
	void InitialOverlapScan();
	void BindTargetDestruction(AActor* Target);
	void UnbindTargetDestruction(AActor* Target);
	void UnbindAllTargetDestruction();

	UFUNCTION()
	void OnTargetDestroyed(AActor* DestroyedActor);

	AActor* ScoreAndPick(const TSet<TWeakObjectPtr<AActor>>& Candidates) const;
	float ScoreCandidate(AActor* Candidate) const;
	bool IsValidCandidate(AActor* Actor) const;
	bool PassesBasicChecks(AActor* Actor) const;
	bool HasLineOfSight(const AActor* Actor, FVector TargetPoint) const;
	void ResolveParams();
	void ApplyOverrides(const FRPGTargetSelectionOverrides& Overrides);

	struct FRPGTargetHistoryEntry
	{
		TWeakObjectPtr<AActor> Actor;
		float Timestamp = 0.f;
		int32 HitCount = 0;
	};
	TArray<FRPGTargetHistoryEntry> TargetHistory;
	float GetHistoryScore(AActor* Candidate) const;
	void RecordTargetSelection(AActor* Target);

	float LostSightTimer = 0.f;
	FTimerHandle OverrideTimerHandle;
};
