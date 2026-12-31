#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EclipseLocalizationLibrary.generated.h"

UCLASS()
class ECLIPSEGAME_API UEclipseLocalizationLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category="ECLIPSE|Localization")
    static FName GetLanguageCode();

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Localization")
    static bool SetLanguageCode(FName LanguageCode);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Settings")
    static float GetLookSensitivity();

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Settings")
    static bool SetLookSensitivity(float Sensitivity);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Localization")
    static TArray<FName> GetSupportedLanguageCodes();

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Localization")
    static FText GetLanguageDisplayName(FName LanguageCode);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Localization")
    static FText Localize(FName Key);
};
