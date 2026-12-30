#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "EclipseBossAttackImpactNotify.generated.h"

UCLASS(meta = (DisplayName = "ECLIPSE Boss Attack Impact"))
class ECLIPSEGAME_API UEclipseBossAttackImpactNotify : public UAnimNotify
{
    GENERATED_BODY()

public:
    virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
