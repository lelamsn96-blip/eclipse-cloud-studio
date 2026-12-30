#include "EclipseBossAttackImpactNotify.h"

#include "EclipseBossBase.h"
#include "Components/SkeletalMeshComponent.h"

void UEclipseBossAttackImpactNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
    Super::Notify(MeshComp, Animation, EventReference);
    if (!MeshComp) return;

    if (AEclipseBossBase* Boss = Cast<AEclipseBossBase>(MeshComp->GetOwner()))
    {
        Boss->NotifyBossAttackImpact();
    }
}
