#pragma once
#include "CoreMinimal.h"
#include "Configuration/ConfigManager.h"
#include "Engine/Engine.h"
#include "SteadyCam_ConfigStruct.generated.h"

/* Struct generated from Mod Configuration Asset '/SteadyCam/SteadyCam_Config' */
USTRUCT(BlueprintType)
struct FSteadyCam_ConfigStruct {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite)
    bool Gas_Mask_Equip{};

    /* Retrieves active configuration value and returns object of this struct containing it */
    static FSteadyCam_ConfigStruct GetActiveConfig(UObject* WorldContext) {
        FSteadyCam_ConfigStruct ConfigStruct{};
        FConfigId ConfigId{"SteadyCam", ""};
        if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull)) {
            UConfigManager* ConfigManager = World->GetGameInstance()->GetSubsystem<UConfigManager>();
            ConfigManager->FillConfigurationStruct(ConfigId, FDynamicStructInfo{FSteadyCam_ConfigStruct::StaticStruct(), &ConfigStruct});
        }
        return ConfigStruct;
    }
};

