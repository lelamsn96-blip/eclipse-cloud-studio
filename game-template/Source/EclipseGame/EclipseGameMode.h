#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "EclipseGameMode.generated.h"

UCLASS()
class ECLIPSEGAME_API AEclipseGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AEclipseGameMode();
    virtual void BeginPlay() override;

private:
    void BuildRuntimeTestArena();
};