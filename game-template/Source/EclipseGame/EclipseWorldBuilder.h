#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/StaticMesh.h"
#include "EclipseWorldBuilder.generated.h"

UCLASS()
class ECLIPSEGAME_API AEclipseWorldBuilder : public AActor
{
    GENERATED_BODY()

public:
    AEclipseWorldBuilder();
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> SphereMesh;

    void AddBlock(const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
    void BuildRuinedSanctuary();
    void BuildLighting();
};
