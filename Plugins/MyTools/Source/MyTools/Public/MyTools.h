// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FMyToolsModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

#pragma region ContentBrowserMenu
	void InitContentBrowserMenuExtension();
	TSharedRef<FExtender> CustomMenuExtender(const TArray<FString>& SelectedPaths);
	void MenuEntry(class FMenuBuilder& MenuBuilder);
	void OnAddPrefixMenuClicked();
	void OnClassifyMenuClicked();
	void OnClearEmptyFoldersMenuClicked();
#pragma endregion

#pragma region CustomTab
	void RegisterCustomTab();
	void UnregisterCustomTab();
	TSharedRef<SDockTab> OnSpawnCustomTab(const FSpawnTabArgs& SpawnTabArgs);
#pragma endregion

private:
	TArray<FString> SelectedFolders;
};
