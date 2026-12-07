#include "PreventPenetration/RPGCameraPenetrationPreventer.h"
#include "Components/PrimitiveComponent.h"
#include "Math/RotationMatrix.h"
#include "Integration/RPGCameraComponent.h"
#include "PreventPenetration/RPGCameraAssistInterface.h"


namespace RPGCameraPenetrationPreventer_Statics
{
	static const FName NAME_IgnoreCameraCollision = TEXT("IgnoreCameraCollision");
}

void URPGCameraPenetrationPreventer::UpdatePreventPenetration(float DeltaTime, FRPGCameraPose& OutPose)
{
	if (!bPreventPenetration)
	{
		return;
	}
	if (PenetrationAvoidanceFeelers.Num() == 0)return;

	AActor* TargetActor = GetTargetActor();

	APawn* TargetPawn = Cast<APawn>(TargetActor);
	AController* TargetController = TargetPawn ? TargetPawn->GetController() : nullptr;
	IRPGCameraAssistInterface* TargetControllerAssist = Cast<IRPGCameraAssistInterface>(TargetController);

	IRPGCameraAssistInterface* TargetActorAssist = Cast<IRPGCameraAssistInterface>(TargetActor);

	TOptional<AActor*> OptionalPPTarget = TargetActorAssist ? TargetActorAssist->GetCameraPreventPenetrationTarget() : TOptional<AActor*>();
	AActor* PPActor = OptionalPPTarget.IsSet() ? OptionalPPTarget.GetValue() : TargetActor;
	IRPGCameraAssistInterface* PPActorAssist = OptionalPPTarget.IsSet() ? Cast<IRPGCameraAssistInterface>(PPActor) : nullptr;

	const UPrimitiveComponent* PPActorRootComponent = Cast<UPrimitiveComponent>(PPActor->GetRootComponent());
	if (PPActorRootComponent)
	{
		FVector ClosestPointOnLineToCapsuleCenter;
		FVector SafeLocation = PPActor->GetActorLocation();
		FMath::PointDistToLine(SafeLocation, OutPose.Rotation.Vector(), OutPose.Position, ClosestPointOnLineToCapsuleCenter);

		float const PushInDistance = PenetrationAvoidanceFeelers[0].Extent + CollisionPushOutDistance;
		float const MaxHalfHeight = PPActor->GetSimpleCollisionHalfHeight() - PushInDistance;
		SafeLocation.Z = FMath::Clamp(ClosestPointOnLineToCapsuleCenter.Z, SafeLocation.Z - MaxHalfHeight, SafeLocation.Z + MaxHalfHeight);

		float DistanceSqr;
		PPActorRootComponent->GetSquaredDistanceToCollision(ClosestPointOnLineToCapsuleCenter, DistanceSqr, SafeLocation);

		if (PenetrationAvoidanceFeelers.Num() > 0)
		{
			SafeLocation += (SafeLocation - ClosestPointOnLineToCapsuleCenter).GetSafeNormal() * PushInDistance;
		}

		bool const bSingleRayPenetrationCheck = !bDoPredictiveAvoidance;
		PreventCameraPenetration(*PPActor, SafeLocation, OutPose.Position, DeltaTime, AimLineToDesiredPosBlockedPct, bSingleRayPenetrationCheck);

		IRPGCameraAssistInterface* AssistArray[] = { TargetControllerAssist, TargetActorAssist, PPActorAssist };

		if (AimLineToDesiredPosBlockedPct < ReportPenetrationPercent)
		{
			for (IRPGCameraAssistInterface* Assist : AssistArray)
			{
				if (Assist)
				{
					Assist->OnCameraPenetratingTarget();
				}
			}
		}
	}
}

void URPGCameraPenetrationPreventer::PreventCameraPenetration(class AActor const& ViewTarget, FVector const& SafeLoc, FVector& CameraLoc, float const& DeltaTime, float& DistBlockedPct, bool bSingleRayOnly)
{
	float HardBlockedPct = DistBlockedPct;
	float SoftBlockedPct = DistBlockedPct;

	FVector BaseRay = CameraLoc - SafeLoc;
	FRotationMatrix BaseRayMatrix(BaseRay.Rotation());
	FVector BaseRayLocalUp, BaseRayLocalFwd, BaseRayLocalRight;

	BaseRayMatrix.GetScaledAxes(BaseRayLocalFwd, BaseRayLocalRight, BaseRayLocalUp);

	float DistBlockedPctThisFrame = 1.f;

	int32 const NumRaysToShoot = bSingleRayOnly ? FMath::Min(1, PenetrationAvoidanceFeelers.Num()) : PenetrationAvoidanceFeelers.Num();
	FCollisionQueryParams SphereParams(SCENE_QUERY_STAT(CameraPen), false, nullptr/*PlayerCamera*/);

	SphereParams.AddIgnoredActor(&ViewTarget);


	FCollisionShape SphereShape = FCollisionShape::MakeSphere(0.f);
	UWorld* World = GetWorld();

	for (int32 RayIdx = 0; RayIdx < NumRaysToShoot; ++RayIdx)
	{
		FRPGPenetrationAvoidanceFeeler& Feeler = PenetrationAvoidanceFeelers[RayIdx];
		if (Feeler.FramesUntilNextTrace <= 0)
		{
			FVector RayTarget;
			{
				FVector RotatedRay = BaseRay.RotateAngleAxis(Feeler.AdjustmentRot.Yaw, BaseRayLocalUp);
				RotatedRay = RotatedRay.RotateAngleAxis(Feeler.AdjustmentRot.Pitch, BaseRayLocalRight);
				RayTarget = SafeLoc + RotatedRay;
			}


			SphereShape.Sphere.Radius = Feeler.Extent;
			ECollisionChannel TraceChannel = ECC_Camera;		

			FHitResult Hit;
			const bool bHit = World->SweepSingleByChannel(Hit, SafeLoc, RayTarget, FQuat::Identity, TraceChannel, SphereShape, SphereParams);


			DrawDebugLine(World, SafeLoc, RayTarget, FColor::Red, true, -1.f, SDPG_Foreground, 10.f);
			DrawDebugSphere(World, SafeLoc, 15.f, 12, FColor::Green, true, -1.f, SDPG_Foreground);
			DrawDebugSphere(World, RayTarget, 15.f, 12, FColor::Magenta, true, -1.f, SDPG_Foreground);


			Feeler.FramesUntilNextTrace = Feeler.TraceInterval;

			const AActor* HitActor = Hit.GetActor();

			UE_LOG(LogTemp, Error, TEXT("[CamPen] bHit=%d | HitActor=%s | bBlockingHit=%d | Component=%s | TraceStart=%s | TraceEnd=%s | HitLoc=%s | Distance=%.2f"),
				bHit,
				HitActor ? *HitActor->GetName() : TEXT("nullptr"),
				Hit.bBlockingHit,
				Hit.Component.IsValid() ? *Hit.Component->GetName() : TEXT("nullptr"),
				*SafeLoc.ToString(),
				*RayTarget.ToString(),
				Hit.bBlockingHit ? *Hit.Location.ToString() : TEXT("N/A"),
				(RayTarget - SafeLoc).Size());

			if (bHit && HitActor)
			{
				bool bIgnoreHit = false;

				if (HitActor->ActorHasTag(RPGCameraPenetrationPreventer_Statics::NAME_IgnoreCameraCollision))
				{
					bIgnoreHit = true;
					SphereParams.AddIgnoredActor(HitActor);
				}

				if (!bIgnoreHit)
				{
					float NewBlockPct = ((Hit.Location - SafeLoc).Size() - CollisionPushOutDistance) / (RayTarget - SafeLoc).Size();
					DistBlockedPctThisFrame = FMath::Min(NewBlockPct, DistBlockedPctThisFrame);

					Feeler.FramesUntilNextTrace = 0;
				}
			}

			if (RayIdx == 0)
			{

				HardBlockedPct = DistBlockedPctThisFrame;
			}
			else
			{
				SoftBlockedPct = DistBlockedPctThisFrame;
			}
		}
		else
		{
			--Feeler.FramesUntilNextTrace;
		}
	}


	if (DistBlockedPct < DistBlockedPctThisFrame)
	{
		if (PenetrationBlendOutTime > DeltaTime)
		{
			DistBlockedPct = DistBlockedPct + DeltaTime / PenetrationBlendOutTime * (DistBlockedPctThisFrame - DistBlockedPct);
		}
		else
		{
			DistBlockedPct = DistBlockedPctThisFrame;
		}
	}
	else
	{
		if (DistBlockedPct > HardBlockedPct)
		{
			DistBlockedPct = HardBlockedPct;
		}
		else if (DistBlockedPct > SoftBlockedPct)
		{
			if (PenetrationBlendInTime > DeltaTime)
			{
				DistBlockedPct = DistBlockedPct - DeltaTime / PenetrationBlendInTime * (DistBlockedPct - SoftBlockedPct);
			}
			else
			{
				DistBlockedPct = SoftBlockedPct;
			}
		}
	}

	DistBlockedPct = FMath::Clamp<float>(DistBlockedPct, 0.f, 1.f);
	if (DistBlockedPct < (1.f - ZERO_ANIMWEIGHT_THRESH))
	{
		CameraLoc = SafeLoc + (CameraLoc - SafeLoc) * DistBlockedPct;
	}
}

AActor* URPGCameraPenetrationPreventer::GetTargetActor() const
{
	URPGCameraComponent* CameraComponent = Cast<URPGCameraComponent>(GetOuter());
	return CameraComponent ? CameraComponent->GetTargetActor() : nullptr;
}