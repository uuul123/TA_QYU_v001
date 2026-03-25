// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeMyTools_init() {}
	static FPackageRegistrationInfo Z_Registration_Info_UPackage__Script_MyTools;
	FORCENOINLINE UPackage* Z_Construct_UPackage__Script_MyTools()
	{
		if (!Z_Registration_Info_UPackage__Script_MyTools.OuterSingleton)
		{
			static const UECodeGen_Private::FPackageParams PackageParams = {
				"/Script/MyTools",
				nullptr,
				0,
				PKG_CompiledIn | 0x00000000,
				0x1561A632,
				0x202D55A2,
				METADATA_PARAMS(0, nullptr)
			};
			UECodeGen_Private::ConstructUPackage(Z_Registration_Info_UPackage__Script_MyTools.OuterSingleton, PackageParams);
		}
		return Z_Registration_Info_UPackage__Script_MyTools.OuterSingleton;
	}
	static FRegisterCompiledInInfo Z_CompiledInDeferPackage_UPackage__Script_MyTools(Z_Construct_UPackage__Script_MyTools, TEXT("/Script/MyTools"), Z_Registration_Info_UPackage__Script_MyTools, CONSTRUCT_RELOAD_VERSION_INFO(FPackageReloadVersionInfo, 0x1561A632, 0x202D55A2));
PRAGMA_ENABLE_DEPRECATION_WARNINGS
