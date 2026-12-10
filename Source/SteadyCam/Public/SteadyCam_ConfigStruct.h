#pragma once
#include "CoreMinimal.h"
#include "Configuration/ConfigManager.h"
#include "Engine/Engine.h"
#include "SteadyCam_ConfigStruct.generated.h"

struct FSteadyCam_ConfigStruct_General_Movement;
struct FSteadyCam_ConfigStruct_Equipment;
struct FSteadyCam_ConfigStruct_Weapons;

USTRUCT(BlueprintType)
struct FSteadyCam_ConfigStruct_General_Movement {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite)
    bool CameraAnimLandSequence{};
};

USTRUCT(BlueprintType)
struct FSteadyCam_ConfigStruct_Equipment {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite)
    bool BuildGunMine_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ParachuteDeploy_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ZiplineAttach_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ZiplineDetach_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool MedkitUse_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool MedkitUse_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool MedkitUse_03_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Eat_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool GasMaskEquip_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Boombox_Boom_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Boombox_Equip_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Boombox_TapeSwitch_01_CameraAnimSequence{};
};

USTRUCT(BlueprintType)
struct FSteadyCam_ConfigStruct_Weapons {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite)
    bool RiflePrimary_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool RebargunPrimary_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool RebargunReload_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Rebargun_AmmoSwap_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ShockShankAttack_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ShockShankAttack_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ShockShankAttack_03_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ShockShankAttack_04_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool StunSpearAttackLeft_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool StunSpearAttackRight_CamerAnimSequence{};
};

/* Struct generated from Mod Configuration Asset '/SteadyCam/SteadyCam_Config' */
USTRUCT(BlueprintType)
struct FSteadyCam_ConfigStruct {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite)
    bool OLDBoombox_Boom_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDBoombox_Equip_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Boombox_Load_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Boombox_Stinger_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDBoombox_TapeSwitch_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDBuildGunMine_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool CameraOLDAnimLandSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool DropPodIntro_01_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool DropPodLanding_01_CameraSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool DropPodShake{};

    UPROPERTY(BlueprintReadWrite)
    bool DropPod_01_CameraSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDEat_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool EmoteSignCameraANimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_BuildgunSpin01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_Clap01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_Facepalm_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_Fingerguns_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_Fingerguns_JUICY_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_Heart_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_RPS_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_ThumbsDown_CameraAnimationSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_ThumbsUp_CameraAnimationSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Emote_Wave_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool FrackerShake_01{};

    UPROPERTY(BlueprintReadWrite)
    bool FrackerShake_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDGasMaskEquip_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDMedkitUse_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDMedkitUse_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDMedkitUse_03_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool NobeliskExplosion_01{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDParachuteDeploy_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDRebargunPrimary_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDRebargunReload_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool RebargunSprint_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDRebargun_AmmoSwap_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDRiflePrimary_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool Run_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDShockShankAttack_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDShockShankAttack_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDShockShankAttack_03_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDShockShankAttack_04_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool ShockShankHit_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool SpaceElevatorImpact_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool SpaceElevatorImpact_02_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool SpaceElevatorImpact_03_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool SpaceElevatorImpact_04_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool SpelevatorImpact_01{};

    UPROPERTY(BlueprintReadWrite)
    bool SpelevatorImpact_02{};

    UPROPERTY(BlueprintReadWrite)
    bool SpelevatorImpact_03{};

    UPROPERTY(BlueprintReadWrite)
    bool SpelevatorImpact_04{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDStunSpearAttackLeft_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDStunSpearAttackRight_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool StunSpearAttack_02_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool StunSpearStinger_01_CamerAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDZiplineAttach_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    bool OLDZiplineDetach_01_CameraAnimSequence{};

    UPROPERTY(BlueprintReadWrite)
    FSteadyCam_ConfigStruct_General_Movement General_Movement{};

    UPROPERTY(BlueprintReadWrite)
    FSteadyCam_ConfigStruct_Equipment Equipment{};

    UPROPERTY(BlueprintReadWrite)
    FSteadyCam_ConfigStruct_Weapons Weapons{};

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

