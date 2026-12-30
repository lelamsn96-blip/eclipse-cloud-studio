#include "EclipseBossAttackImpactNotify.h"

#include "EclipseBossBase.h"
#include "Components/SkeletalMeshComponent.h"

void UEclipseBossAttackImpactNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
    Super::Notify(MeshComp, Animation);
    if (!MeshComp) return;

    if (AEclipseBossBase* Boss = Cast<AEclipseBossBase>(MeshComp->GetOwner()))
    {
        Boss->NotifyBossAttackImpact();
    }
}
