#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "EclipseBossWeaponTraceNotifyState.generated.h"

UCLASS(meta = (DisplayName = "ECLIPSE Boss Weapon Trace"))
class ECLIPSEGAME_API UEclipseBossWeaponTraceNotifyState : public UAnimNotifyState
{
    GENERATED_BODY()

public:
    virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
    virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
    virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon Trace")
    FName InnerSocket = TEXT("weapon_base");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon Trace")
    FName OuterSocket = TEXT("weapon_tip");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon Trace", meta = (ClampMin = "0.0", ClampMax = "3.0"))
    float DamageMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon Trace", meta = (ClampMin = "2.0", ClampMax = "60.0"))
    float TraceRadius = 12.0f;
};
