// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "UObject/UnrealType.h"

DECLARE_LOG_CATEGORY_EXTERN(LogSteadyCam, Verbose, All);

class FSteadyCamModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
private:
	virtual void OnWorldReady(UWorld* World, const UWorld::InitializationValues IVS);
	
	FDelegateHandle PostWorldInitHandle;
};
