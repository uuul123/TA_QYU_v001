// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "MyAssetActionUtility.h"
#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef MYTOOLS_MyAssetActionUtility_generated_h
#error "MyAssetActionUtility.generated.h already included, missing '#pragma once' in MyAssetActionUtility.h"
#endif
#define MYTOOLS_MyAssetActionUtility_generated_h

#define FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execTestInput); \
	DECLARE_FUNCTION(execAddPrefixes); \
	DECLARE_FUNCTION(execPrintInfo); \
	DECLARE_FUNCTION(execTestDebug);


#define FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUMyAssetActionUtility(); \
	friend struct Z_Construct_UClass_UMyAssetActionUtility_Statics; \
public: \
	DECLARE_CLASS(UMyAssetActionUtility, UAssetActionUtility, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/MyTools"), NO_API) \
	DECLARE_SERIALIZER(UMyAssetActionUtility)


#define FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UMyAssetActionUtility(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	UMyAssetActionUtility(UMyAssetActionUtility&&); \
	UMyAssetActionUtility(const UMyAssetActionUtility&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UMyAssetActionUtility); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UMyAssetActionUtility); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UMyAssetActionUtility) \
	NO_API virtual ~UMyAssetActionUtility();


#define FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_14_PROLOG
#define FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_INCLASS_NO_PURE_DECLS \
	FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h_17_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> MYTOOLS_API UClass* StaticClass<class UMyAssetActionUtility>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_Unreal_Projects_TA_QYU_v001_Plugins_MyTools_Source_MyTools_Public_MyAssetActionUtility_h


PRAGMA_ENABLE_DEPRECATION_WARNINGS
