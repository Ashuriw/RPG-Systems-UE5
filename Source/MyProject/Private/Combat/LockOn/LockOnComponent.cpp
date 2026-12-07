// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat/LockOn/LockOnComponent.h"
#include "Combat/TargetSelect/TargetSelectorComponent.h"
#include "Combat/TargetSelect/Interface/TargetableInterface.h"

ULockOnComponent::ULockOnComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void ULockOnComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!IsLockOnEnabled()) return;

    UpdateCamera(DeltaTime);
    if (bLockActorRotation)
        UpdateActorRotation(DeltaTime);
}

void ULockOnComponent::BeginPlay()
{
    Super::BeginPlay();
    
}

void ULockOnComponent::SetTargetSelector(UTargetSelectorComponent* Selector)
{
    TargetSelector = Selector;
}

void ULockOnComponent::EnableLockOn(bool bEnable)
{
    if (!TargetSelector) return;
    if (bEnable)
		TargetSelector->AcquireTarget();
    else
        TargetSelector->ClearTarget();
}

bool ULockOnComponent::IsLockOnEnabled()const
{
    return TargetSelector && TargetSelector->HasTarget();
}

bool ULockOnComponent::SwitchTarget(ETargetSwitchDirection Direction, float StickMagnitude)
{
    if (!TargetSelector || !TargetSelector->HasTarget())
        return false;

    const UWorld* W = GetWorld();
    if (!W) return false;

    float Now = W->GetTimeSeconds();

    // 1. 时间冷却
    if (Now - LastSwitchTime < SwitchCooldown)
        return false;

    // 2. 摇杆迟滞：必须先从高位回中，才允许下一次切
    if (StickMagnitude > 0.f)
    {
        if (StickMagnitude < StickTriggerThreshold)
        {
            bStickReleased = true;   // 回中
            return false;
        }
        if (!bStickReleased)
            return false;           // 还没松过摇杆，不连切
    }

    bool bOk = TargetSelector->SwitchTarget(Direction);
    if (bOk)
    {
        LastSwitchTime = Now;
        bStickReleased = false;     // 消耗掉这次“推”的状态
    }
    return bOk;
}

void ULockOnComponent::UpdateCamera(float DeltaTime)
{
    AActor* Target = TargetSelector->CurrentTarget;
    if (!Target || !Target->Implements<UTargetableInterface>()) return;

    APawn* Pawn = Cast<APawn>(GetOwner());
    if (!Pawn) return;
    APlayerController* PC = Pawn->GetController<APlayerController>();
    if (!PC) return;

    FVector CameraLoc; FRotator CameraRot;
    PC->GetPlayerViewPoint(CameraLoc, CameraRot);

    FVector TargetPoint = ITargetableInterface::Execute_GetTargetPoint(Target);
    TargetPoint.Z += TargetPointZOffset;

    if (bEnableLeadPrediction)
        TargetPoint += CalculateLeadPrediction(Target);

    FRotator Desired = (TargetPoint - CameraLoc).Rotation();
    Desired.Pitch = FMath::Clamp(Desired.Pitch, PitchClampMin, PitchClampMax);
    Desired.Roll = CameraRot.Roll;

    FRotator NewRot = FMath::RInterpTo(CameraRot, Desired, DeltaTime, CameraInterpSpeed);
    PC->SetControlRotation(NewRot);
}

void ULockOnComponent::UpdateActorRotation(float DeltaTime)
{
    AActor* Target = TargetSelector->CurrentTarget;
    if (!Target || !Target->Implements<UTargetableInterface>()) return;

    AActor* Owner = GetOwner();
    FVector TargetPoint = ITargetableInterface::Execute_GetTargetPoint(Target);
    FRotator ToTarget = (TargetPoint - Owner->GetActorLocation()).Rotation();

    FRotator NewRot = FMath::RInterpTo(
        Owner->GetActorRotation(),
        FRotator(0.f, ToTarget.Yaw, 0.f),
        DeltaTime, ActorYawInterpSpeed);
    Owner->SetActorRotation(NewRot);
}

FVector ULockOnComponent::CalculateLeadPrediction(AActor* Target)
{
    if (!Target || !GetOwner()) return FVector::ZeroVector;

    FVector TargetVelocity = FVector::ZeroVector;
    if (UPrimitiveComponent* RootPrim = Cast<UPrimitiveComponent>(Target->GetRootComponent()))
        TargetVelocity = RootPrim->GetPhysicsLinearVelocity();
    else if (APawn* Pawn = Cast<APawn>(Target))
        TargetVelocity = Pawn->GetVelocity();

    if (TargetVelocity.IsNearlyZero() || ProjectileSpeed <= 0.f)
        return FVector::ZeroVector;

    float Dist = FVector::Dist(GetOwner()->GetActorLocation(),
        ITargetableInterface::Execute_GetTargetPoint(Target));
    float FlightTime = FMath::Min(Dist / ProjectileSpeed, MaxPredictionTime);

    FVector PredictedOffset = TargetVelocity * FlightTime;
    SmoothedPredictionOffset = FMath::VInterpTo(
        SmoothedPredictionOffset, PredictedOffset,
        GetWorld()->GetDeltaSeconds(), PredictionInterpSpeed);

    return SmoothedPredictionOffset;
}

FVector ULockOnComponent::GetLockOnMoveDirection(const FVector2D& Input) const
{
    if (!TargetSelector || !TargetSelector->HasTarget())
        return FVector::ZeroVector;

    AActor* Target = TargetSelector->CurrentTarget;
    AActor* Owner = GetOwner();

    FVector ToTarget = (ITargetableInterface::Execute_GetTargetPoint(Target) - Owner->GetActorLocation()).GetSafeNormal2D();
    FVector Right = FVector::CrossProduct(FVector::UpVector, ToTarget).GetSafeNormal();

    return ToTarget * Input.Y + Right * Input.X;
}

