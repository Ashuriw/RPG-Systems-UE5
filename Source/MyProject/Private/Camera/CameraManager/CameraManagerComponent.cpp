#include "Camera/CameraManager/CameraManagerComponent.h"
#include "GameFramework/SpringArmComponent.h"


UCameraManagerComponent::UCameraManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UCameraManagerComponent::Initialize(USpringArmComponent* InSpringArm)
{
    check(InSpringArm);
    SpringArm = InSpringArm;
}

void UCameraManagerComponent::PushRequest(ICameraControlRequest* Request, FName Flag)
{
    if (!Request) return;
    if (!SpringArm.IsValid()) return;
    if (RequestStack.ContainsByPredicate([Flag](const FCameraRequestEntry& Entry)
        {
            return Entry.Flag == Flag;
        })) return;//Flag 作为资源锁，同 Flag 拒绝

    UObject* Obj = Request->GetRequestObject();
	if (!Obj) return;

    FCameraRequestEntry Entry;
    Entry.Request = Obj;
    Entry.Flag = Flag;

	ICameraControlRequest* OldTop = RequestStack.Num() > 0 ? RequestStack.Last().Get() : nullptr;

    RequestStack.Add(Entry);
    SortStack();

    // 检查栈顶是否变化
    ICameraControlRequest* NewTop = RequestStack.Last().Get();
    if (NewTop == Request)
    {
        // 新请求成为栈顶
        if(OldTop)
        {
            OldTop->OnReleased(SpringArm.Get());
		}
        NewTop->OnAcquired(SpringArm.Get());
    }
    
}

void UCameraManagerComponent::PopRequest(FName Flag)
{
	if (!SpringArm.IsValid()) return;

    int32 Index = RequestStack.IndexOfByPredicate([Flag](const FCameraRequestEntry& E)
        {
            return E.Get() && E.Flag == Flag;
        });

    if (Index == INDEX_NONE) return;

    ICameraControlRequest* Removed = RequestStack[Index].Get();
    bool bWasTop = (Index == RequestStack.Num() - 1);

    if (bWasTop && Removed)
    {
        Removed->OnReleased(SpringArm.Get());
    }

    RequestStack.RemoveAt(Index);

    // 如果移除的是栈顶，新的栈顶需要触发 OnAcquired
    if (bWasTop && RequestStack.Num() > 0)
    {
        ICameraControlRequest* NewTop = RequestStack.Last().Get();
        if (NewTop)
        {
            NewTop->OnAcquired(SpringArm.Get());
        }
    }
}

void UCameraManagerComponent::SortStack()
{
    RequestStack.StableSort([](const FCameraRequestEntry& A, const FCameraRequestEntry& B)
        {
            ICameraControlRequest* ReqA = A.Get();
            ICameraControlRequest* ReqB = B.Get();
            if (!ReqA || !ReqB) return false;

            int32 PriA = ReqA->GetPriority();
            int32 PriB = ReqB->GetPriority();

            return PriA < PriB;  // 同优先级后入优先，StableSort 保证了后入的在前
        });
}

void UCameraManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (RequestStack.Num() > 0)
    {
        ApplyTopRequest(DeltaTime);
    }
    else if (bEnableDefaultFallback)
    {
        ApplyDefaultFallback(DeltaTime);
    }
}

void UCameraManagerComponent::ApplyTopRequest(float DeltaTime)
{
	if (!SpringArm.IsValid()) return;

    ICameraControlRequest* Top = RequestStack.Last().Get();
    if (Top)
    {
        Top->UpdateCamera(DeltaTime, SpringArm.Get());
    }
}

void UCameraManagerComponent::ApplyDefaultFallback(float DeltaTime)
{
    // 防御性编程：栈空时，将 SpringArm 平滑回归到默认相对旋转
    //这个情况应该不太可能出现，希望别在调试时看到你   ╥﹏╥...
	if (!SpringArm.IsValid()) return;

    FRotator Current = SpringArm->GetRelativeRotation();
    FRotator Target = DefaultRelativeRotation;
    FRotator NewRot = FMath::RInterpTo(Current, Target, DeltaTime, DefaultFallbackInterpSpeed);
    SpringArm->SetRelativeRotation(NewRot);
}

FName UCameraManagerComponent::GetTopFlag() const
{
    if (RequestStack.Num() == 0) return NAME_None;

    return RequestStack.Last().Flag;
}

int32 UCameraManagerComponent::GetTopPriority() const
{
    if (RequestStack.Num() == 0) return -1;
    ICameraControlRequest* Top = RequestStack.Last().Get();
    return Top ? Top->GetPriority() : -1;
}