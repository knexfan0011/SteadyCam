// Copyright Epic Games, Inc. All Rights Reserved.

#include "SteadyCam.h"
#include "SteadyCam_ConfigStruct.h"

#include <any>

#include "Modules/ModuleManager.h"
#include "UObject/UnrealType.h"
#include "UObject/UObjectGlobals.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"
#include "MovieSceneSequence.h"
#include "MovieScene.h"
#include "MovieSceneBinding.h"
#include "MovieSceneTrack.h"
#include "MovieSceneSection.h"
#include "Compilation/MovieSceneCompiledDataManager.h"

#define LOCTEXT_NAMESPACE "FSteadyCamModule"

DEFINE_LOG_CATEGORY(LogSteadyCam);

// Edit this list to choose which camera animations get disabled.
static const TArray<FString> TargetSequences = {
	TEXT("CameraAnimLandSequence"),
	TEXT("BuildGunMine_01_CameraAnimSequence"),
	
	TEXT("ShockShankAttack_01_CameraAnimSequence"),
	TEXT("ShockShankAttack_02_CameraAnimSequence"),
	TEXT("ShockShankAttack_03_CameraAnimSequence"),
	TEXT("ShockShankAttack_04_CameraAnimSequence"),
	TEXT("ShockShankHit_01_CameraAnimSequence"),
	
	TEXT("StunSpearStinger_01_CamerAnimSequence"),
	TEXT("StunSpearAttack_02_CamerAnimSequence"),
	TEXT("StunSpearAttackLeft_CamerAnimSequence"),
	TEXT("StunSpearAttackRight_CamerAnimSequence"),
	
	TEXT("ParachuteDeploy_CameraAnimSequence"),
	
	TEXT("MedkitUse_01_CameraAnimSequence"),
	TEXT("MedkitUse_02_CameraAnimSequence"),
	TEXT("MedkitUse_03_CameraAnimSequence"),
	
	TEXT("Rebargun_AmmoSwap_CameraAnimSequence"),
	TEXT("RebargunPrimary_02_CameraAnimSequence"),
	TEXT("RebargunReload_CameraAnimSequence"),
	TEXT("RebargunSprint_CameraAnimSequence"),

	TEXT("RiflePrimary_01_CameraAnimSequence"),
	
	TEXT("ZiplineAttach_01_CameraAnimSequence"),
	TEXT("ZiplineDetach_01_CameraAnimSequence")
};
static const TArray<FString> allAnimNames = {
	TEXT("BuildGunMine_01_CameraAnimSequence"),
	TEXT("Boombox_Boom_01_CameraAnimSequence"),
	TEXT("Boombox_Equip_01_CameraAnimSequence"),
	TEXT("Boombox_Load_01_CameraAnimSequence"),
	TEXT("Boombox_Stinger_01_CameraAnimSequence"),
	TEXT("Boombox_TapeSwitch_01_CameraAnimSequence"),
	TEXT("BuildGunMine_01_CameraAnimSequence"),
	TEXT("CameraAnimLandSequence"),
	TEXT("DropPodIntro_01_CamerAnimSequence"),
	TEXT("DropPodLanding_01_CameraSequence"),
	TEXT("DropPodShake"),
	TEXT("DropPod_01_CameraSequence"),
	TEXT("Eat_02_CameraAnimSequence"),
	TEXT("EmoteSignCameraANimSequence"),
	TEXT("Emote_BuildgunSpin01_CameraAnimSequence"),
	TEXT("Emote_Clap01_CameraAnimSequence"),
	TEXT("Emote_Facepalm_CameraAnimSequence"),
	TEXT("Emote_Fingerguns_CameraAnimSequence"),
	TEXT("Emote_Fingerguns_JUICY_CameraAnimSequence"),
	TEXT("Emote_Heart_CameraAnimSequence"),
	TEXT("Emote_RPS_CameraAnimSequence"),
	TEXT("Emote_ThumbsDown_CameraAnimationSequence"),
	TEXT("Emote_ThumbsUp_CameraAnimationSequence"),
	TEXT("Emote_Wave_CameraAnimSequence"),
	TEXT("FrackerShake_01"),
	TEXT("FrackerShake_01_CameraAnimSequence"),
	TEXT("GasMaskEquip_01_CameraAnimSequence"),
	TEXT("MedkitUse_01_CameraAnimSequence"),
	TEXT("MedkitUse_02_CameraAnimSequence"),
	TEXT("MedkitUse_03_CameraAnimSequence"),
	TEXT("NobeliskExplosion_01"),
	TEXT("ParachuteDeploy_CameraAnimSequence"),
	TEXT("RebargunPrimary_02_CameraAnimSequence"),
	TEXT("RebargunReload_CameraAnimSequence"),
	TEXT("RebargunSprint_CameraAnimSequence"),
	TEXT("Rebargun_AmmoSwap_CameraAnimSequence"),
	TEXT("RiflePrimary_01_CameraAnimSequence"),
	TEXT("Run_01_CameraAnimSequence"),
	TEXT("ShockShankAttack_01_CameraAnimSequence"),
	TEXT("ShockShankAttack_02_CameraAnimSequence"),
	TEXT("ShockShankAttack_03_CamerAnimSequence"),
	TEXT("ShockShankAttack_04_CameraAnimSequence"),
	TEXT("ShockShankHit_01_CameraAnimSequence"),
	TEXT("SpaceElevatorImpact_01_CameraAnimSequence"),
	TEXT("SpaceElevatorImpact_02_CameraAnimSequence"),
	TEXT("SpaceElevatorImpact_03_CameraAnimSequence"),
	TEXT("SpaceElevatorImpact_04_CameraAnimSequence"),
	TEXT("SpelevatorImpact_01"),
	TEXT("SpelevatorImpact_02"),
	TEXT("SpelevatorImpact_03"),
	TEXT("SpelevatorImpact_04"),
	TEXT("StunSpearAttackLeft_CamerAnimSequence"),
	TEXT("StunSpearAttackRight_CamerAnimSequence"),
	TEXT("StunSpearAttack_02_CamerAnimSequence"),
	TEXT("StunSpearStinger_01_CamerAnimSequence"),
	TEXT("ZiplineAttach_01_CameraAnimSequence"),
	TEXT("ZiplineDetach_01_CameraAnimSequence")
};

static bool FindBoolInStruct(const UStruct* Struct, const void* Container, const FName& Name, bool& OutValue)
{
	UE_LOG(LogSteadyCam, Display, TEXT("Looking for '%s' in Struct '%s'"), *Name.ToString(), *Struct->GetFName().ToString());
	
	// Direct hit on this level
	if (const FBoolProperty* BoolProp = CastField<FBoolProperty>(Struct->FindPropertyByName(Name)))
	{
		OutValue = BoolProp->GetPropertyValue_InContainer(Container);
		UE_LOG(LogSteadyCam, Display, TEXT("Found it! Value is '%s'"), OutValue ? TEXT("enabled") : TEXT("muted"));
		return true;
	}
	else {
		UE_LOG(LogSteadyCam, Display, TEXT("Couldn't find it :("));
	}

	// Otherwise descend into nested structs (sections)
	for (TFieldIterator<FStructProperty> It(Struct); It; ++It)
	{
		const void* InnerContainer = It->ContainerPtrToValuePtr<void>(Container);
		if (FindBoolInStruct(It->Struct, InnerContainer, Name, OutValue))
		{
			return true;
		}
	}
	return false;
}

static bool GetAnimEnabled(const FSteadyCam_ConfigStruct& Config, const FName& AnimName, bool bDefault = false) {
	bool Value = bDefault;
	if (FindBoolInStruct(FSteadyCam_ConfigStruct::StaticStruct(), &Config, AnimName, Value))
	{
		return Value;
	}

	UE_LOG(LogSteadyCam, Warning, TEXT("No Config Entry for '%s', using default %d"), *AnimName.ToString(), bDefault);
	return bDefault;
}
static int32 SetSequence(UMovieSceneSequence* Sequence, int32& OutSectionCount, bool targetValue) {
	OutSectionCount = 0;

	UMovieScene* MovieScene = Sequence->GetMovieScene();
	if (!MovieScene) return 0;

	TArray<UMovieSceneTrack*> Tracks;
	Tracks.Append(MovieScene->GetTracks());
	for (const FMovieSceneBinding& Binding : MovieScene->GetBindings())
	{
		Tracks.Append(Binding.GetTracks());
	}

	int32 setToTargetValueCount = 0;
	for (UMovieSceneTrack* Track : Tracks)
	{
		if (!Track) continue;
		for (UMovieSceneSection* Section : Track->GetAllSections())
		{
			if (!Section) continue;

			++OutSectionCount;
			Section->SetIsActive(targetValue);
			Section->MarkAsChanged();
			if (Section->IsActive() == targetValue)
			{
				++setToTargetValueCount;
			}
		}
		Track->MarkAsChanged();
	}
	MovieScene->MarkAsChanged();
	UMovieSceneCompiledDataManager::GetPrecompiledData()->Reset(Sequence);
	return setToTargetValueCount;
}
// Mute every section of every track in the sequence. Returns how many sections ended up muted.
static int32 MuteSequence(UMovieSceneSequence* Sequence, int32& OutSectionCount)
{
	OutSectionCount = 0;

	UMovieScene* MovieScene = Sequence->GetMovieScene();
	if (!MovieScene) return 0;

	TArray<UMovieSceneTrack*> Tracks;
	Tracks.Append(MovieScene->GetTracks());
	for (const FMovieSceneBinding& Binding : MovieScene->GetBindings())
	{
		Tracks.Append(Binding.GetTracks());
	}

	int32 MutedCount = 0;
	for (UMovieSceneTrack* Track : Tracks)
	{
		if (!Track) continue;
		for (UMovieSceneSection* Section : Track->GetAllSections())
		{
			if (!Section) continue;
			
			++OutSectionCount;
			Section->SetIsActive(false);
			Section->MarkAsChanged();
			if (!Section->IsActive())
			{
				++MutedCount;
			}
		}
		Track->MarkAsChanged();
	}
	MovieScene->MarkAsChanged();
	UMovieSceneCompiledDataManager::GetPrecompiledData()->Reset(Sequence);
	return MutedCount;
}

void FSteadyCamModule::StartupModule()
{
	UE_LOG(LogSteadyCam, Display, TEXT("SteadyCam starting up"));

	PostWorldInitHandle = FWorldDelegates::OnPostWorldInitialization.AddRaw(
		this, &FSteadyCamModule::OnWorldReady);

	/*
	IAssetRegistry& AssetRegistry =
		FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").Get();

	TArray<FAssetData> Assets;
	AssetRegistry.GetAssetsByPath(
		FName(TEXT("/Game/FactoryGame/Character/Player/CameraShake")),
		Assets,
		bRecursive= false);

	const FTopLevelAssetPath CameraAnimClass(TEXT("/Script/TemplateSequence"), TEXT("CameraAnimationSequence"));

	for (const FAssetData& Asset : Assets)
	{
		if (Asset.AssetClassPath != CameraAnimClass) continue;

		const FString Name = Asset.AssetName.ToString();
		if (!TargetSequences.Contains(Name)) continue;


		UMovieSceneSequence* Sequence = Cast<UMovieSceneSequence>(Asset.GetAsset());
		if (!Sequence)
		{
			UE_LOG(LogSteadyCam, Warning, TEXT("Could not load %s"), *Name);
			continue;
		}

		int32 SectionCount = 0;
		const int32 Muted = MuteSequence(Sequence, SectionCount);

		// Keep the loaded asset alive so our change isn't lost to garbage collection
		Sequence->AddToRoot();

		UE_LOG(LogSteadyCam, Display, TEXT("%s: muted %d of %d sections"), *Name, Muted, SectionCount);
	}*/
}


void FSteadyCamModule::OnWorldReady(UWorld* World, const UWorld::InitializationValues IVS)
{
	UE_LOG(LogSteadyCam, Display, TEXT("SteadyCam::OnWorldReady called"));

	if (!World || !World->IsGameWorld()) return;
	// Early engine-init world: no game instance yet, config system not available
	if (!World->GetGameInstance()) return;

	const FSteadyCam_ConfigStruct Config = FSteadyCam_ConfigStruct::GetActiveConfig(World);
	IAssetRegistry& AssetRegistry =
		FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").Get();

	TArray<FAssetData> Assets;
	AssetRegistry.GetAssetsByPath(
		FName(TEXT("/Game/FactoryGame/Character/Player/CameraShake")),
		Assets,
		/*bRecursive=*/ false);
	const FTopLevelAssetPath CameraAnimClass(TEXT("/Script/TemplateSequence"), TEXT("CameraAnimationSequence"));

	//bool flag = Config.Gas_Mask_Equip;
	//UE_LOG(LogSteadyCam, Display, TEXT("Config loaded: Gas_Mask_Equip = %s"), Config.GasMaskEquip_01_CameraAnimSequence ? TEXT("+true") : TEXT("+false"));
	//if (!Config.GasMaskEquip_01_CameraAnimSequence) return;  // Config false --> Nothing happens --> Anim still plays
	//															Config true  --> Below happens --> Anim disabled
	
	for (const FAssetData& Asset : Assets)
	{
		if (Asset.AssetClassPath != CameraAnimClass) continue;

		const FName Name = Asset.AssetName;
		if (!allAnimNames.Contains(Name.ToString())) continue;

		UMovieSceneSequence* Sequence = Cast<UMovieSceneSequence>(Asset.GetAsset());
		if (!Sequence)
		{
			UE_LOG(LogSteadyCam, Warning, TEXT("Could not load %s"), *Name.ToString());
			continue;
		}

		bool enabledValue = GetAnimEnabled(Config, Name);

		int32 SectionCount = 0;
		const int32 Muted = SetSequence(Sequence, SectionCount, enabledValue);

		// Keep the loaded asset alive so our change isn't lost to garbage collection
		Sequence->AddToRoot();

		UE_LOG(LogSteadyCam, Display, TEXT("%d of %d sections %s of %s "), Muted, SectionCount, enabledValue ? TEXT("enabled") : TEXT("muted"), *Name.ToString());
	}
}

void FSteadyCamModule::ShutdownModule()
{
	FWorldDelegates::OnPostWorldInitialization.Remove(PostWorldInitHandle);
}


#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FSteadyCamModule, SteadyCam)