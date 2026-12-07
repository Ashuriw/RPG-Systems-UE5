#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * Runtime module for the RPG Target Selection system.
 * Registers the component, data asset, interface and scoring strategy
 * so they are available to Blueprints and other gameplay code.
 */
class FRPGTargetSelectionModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
