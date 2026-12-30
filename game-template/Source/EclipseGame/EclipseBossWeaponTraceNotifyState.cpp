#include "EclipseBossWeaponTraceNotifyState.h"

#include "EclipseBossBase.h"
#include "Components/SkeletalMeshComponent.h"

void UEclipseBossWeaponTraceNotifyState::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
    if (!MeshComp) return;

    if (AEclipseBossBase* Boss = Cast<AEclipseBossBase>(MeshComp->GetOwner()))
    {
        Boss->BeginBossWeaponTrace(InnerSocket, OuterSocket, DamageMultiplier, TraceRadius);
    }
}

void UEclipseBossWeaponTraceNotifyState::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
    if (!MeshComp) return;

    if (AEclipseBossBase* Boss = Cast<AEclipseBossBase>(MeshComp->GetOwner()))
    {
        Boss->TickBossWeaponTrace(InnerSocket, OuterSocket);
    }
}

void UEclipseBossWeaponTraceNotifyState::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
    Super::NotifyEnd(MeshComp, Animation, EventReference);
    if (!MeshComp) return;

    if (AEclipseBossBase* Boss = Cast<AEclipseBossBase>(MeshComp->GetOwner()))
    {
        Boss->EndBossWeaponTrace();
    }
}
