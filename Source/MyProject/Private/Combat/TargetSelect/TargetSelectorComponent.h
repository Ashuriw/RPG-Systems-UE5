// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/TargetSelectionTypes.h"
#include "Combat/TargetSelect/Data/TargetSelectionDataAsset.h"
#include "Combat/TargetSelect/Data/TargetSelectionOverrides.h"
#include "TargetSelectorComponent.generated.h"

UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTargetChangedDelegate, AActor*, NewTarget);
UDELEGATE()
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTargetSwitchedDelegate, AActor*, OldTarget, AActor*, NewTarget);

class USphereComponent;
struct FHitResult;

UCLASS(ClassGroup = "Combat|TargetSelection", meta = (BlueprintSpawnableComponent))
class UTargetSelectorComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTargetSelectorComponent();

    // ==== 配置 ====
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetSelector|Preset")
    TObjectPtr<UTargetSelectionDataAsset> SelectionPreset;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetSelector|Overrides",
        meta = (EditCondition = "SelectionPreset != nullptr", EditConditionHides))
    FTargetSelectionOverrides InlineOverrides;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TargetSelector")
    bool bAutoAcquireOnTick = false;

	// ==== 状态 ====
    UPROPERTY(BlueprintReadOnly, Category = "TargetSelector")
    TObjectPtr<AActor> CurrentTarget;

    UPROPERTY(BlueprintReadOnly, Category = "TargetSelector")
    FTargetSelectionParams ResolvedParams;

    UPROPERTY(BlueprintAssignable, Category = "TargetSelector")
    FTargetChangedDelegate OnTargetSelected;

    UPROPERTY(BlueprintAssignable, Category = "TargetSelector")
    FTargetChangedDelegate OnTargetDeselected;

    UPROPERTY(BlueprintAssignable, Category = "TargetSelector")
    FTargetSwitchedDelegate OnTargetSwitched;

	// ==== 功能 ====
    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    void SetTarget(AActor* NewTarget);

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    bool AcquireTarget();

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    void ClearTarget();

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    bool SwitchTarget(ETargetSwitchDirection Direction);

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    TArray<AActor*> GetAllCandidatesForBP() const;

    TSet<TWeakObjectPtr<AActor>> GetAllCandidates() const;

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    bool ValidateCurrentTarget();

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    void SetSelectionPreset(UTargetSelectionDataAsset* NewPreset);

    UFUNCTION(BlueprintCallable, Category = "TargetSelector")
    void ApplyRuntimeOverride(const FTargetSelectionOverrides& TempOverride, float Duration);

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
    void GetValidCandidates(TSet<TWeakObjectPtr<AActor>>& OutResult)const;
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
    void ResolveParams();
    void ApplyOverrides(const FTargetSelectionOverrides& Overrides);

    struct FTargetHistoryEntry
    {
        TWeakObjectPtr<AActor> Actor;
        float Timestamp = 0.f;
        int32 HitCount = 0;
    };
    TArray<FTargetHistoryEntry> TargetHistory;
    float GetHistoryScore(AActor* Candidate) const;
    void RecordTargetSelection(AActor* Target);

    float LostSightTimer = 0.f;
    FTimerHandle OverrideTimerHandle;
};
