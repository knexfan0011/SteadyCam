// Copyright Epic Games, Inc. All Rights Reserved.

#include "SteadyCam.h"
#include "SteadyCam_ConfigStruct.h"

#include "Modules/ModuleManager.h"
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

	IAssetRegistry& AssetRegistry =
		FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").Get();

	TArray<FAssetData> Assets;
	AssetRegistry.GetAssetsByPath(
		FName(TEXT("/Game/FactoryGame/Character/Player/CameraShake")),
		Assets,
		/*bRecursive=*/ false);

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
	}
}

void FSteadyCamModule::OnWorldReady(UWorld* World, const UWorld::InitializationValues IVS)
{
	UE_LOG(LogSteadyCam, Display, TEXT("SteadyCam::OnWorldReady called"));

	if (!World || !World->IsGameWorld()) return;
	// Early engine-init world: no game instance yet, config system not available
	if (!World->GetGameInstance()) return;

	const FSteadyCam_ConfigStruct Config = FSteadyCam_ConfigStruct::GetActiveConfig(World);

	//bool flag = Config.Gas_Mask_Equip;
	UE_LOG(LogSteadyCam, Display, TEXT("Config loaded: Gas_Mask_Equip = %s"), Config.GasMaskEquip_01_CameraAnimSequence ? TEXT("+true") : TEXT("+false"));
	if (!Config.GasMaskEquip_01_CameraAnimSequence) return;  // Config false --> Nothing happens --> Anim still plays
	//										Config true  --> Below happens --> Anim disabled

	IAssetRegistry& AssetRegistry =
		FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").Get();

	TArray<FAssetData> Assets;
	AssetRegistry.GetAssetsByPath(
		FName(TEXT("/Game/FactoryGame/Character/Player/CameraShake")),
		Assets,
		/*bRecursive=*/ false);
	const FTopLevelAssetPath CameraAnimClass(TEXT("/Script/TemplateSequence"), TEXT("CameraAnimationSequence"));

	for (const FAssetData& Asset : Assets)
	{
		if (Asset.AssetClassPath != CameraAnimClass) continue;

		const FString Name = Asset.AssetName.ToString();
		if (Name != TEXT("GasMaskEquip_01_CameraAnimSequence")) continue;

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
	}
}

void FSteadyCamModule::ShutdownModule()
{
	FWorldDelegates::OnPostWorldInitialization.Remove(PostWorldInitHandle);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FSteadyCamModule, SteadyCam)