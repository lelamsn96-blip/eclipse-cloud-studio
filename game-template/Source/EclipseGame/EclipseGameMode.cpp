#include "EclipseGameMode.h"
#include "EclipseCharacter.h"

AEclipseGameMode::AEclipseGameMode()
{
    DefaultPawnClass = AEclipseCharacter::StaticClass();
}