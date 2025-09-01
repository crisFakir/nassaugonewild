// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "NassauGoneWildGameMode.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeNassauGoneWildGameMode() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_AGameModeBase();
NASSAUGONEWILD_API UClass* Z_Construct_UClass_ANassauGoneWildGameMode();
NASSAUGONEWILD_API UClass* Z_Construct_UClass_ANassauGoneWildGameMode_NoRegister();
UPackage* Z_Construct_UPackage__Script_NassauGoneWild();
// ********** End Cross Module References **********************************************************

// ********** Begin Class ANassauGoneWildGameMode **************************************************
void ANassauGoneWildGameMode::StaticRegisterNativesANassauGoneWildGameMode()
{
}
FClassRegistrationInfo Z_Registration_Info_UClass_ANassauGoneWildGameMode;
UClass* ANassauGoneWildGameMode::GetPrivateStaticClass()
{
	using TClass = ANassauGoneWildGameMode;
	if (!Z_Registration_Info_UClass_ANassauGoneWildGameMode.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("NassauGoneWildGameMode"),
			Z_Registration_Info_UClass_ANassauGoneWildGameMode.InnerSingleton,
			StaticRegisterNativesANassauGoneWildGameMode,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_ANassauGoneWildGameMode.InnerSingleton;
}
UClass* Z_Construct_UClass_ANassauGoneWildGameMode_NoRegister()
{
	return ANassauGoneWildGameMode::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ANassauGoneWildGameMode_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "/**\n *  Simple GameMode for a third person game\n */" },
#endif
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "NassauGoneWildGameMode.h" },
		{ "ModuleRelativePath", "NassauGoneWildGameMode.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Simple GameMode for a third person game" },
#endif
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ANassauGoneWildGameMode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_ANassauGoneWildGameMode_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AGameModeBase,
	(UObject* (*)())Z_Construct_UPackage__Script_NassauGoneWild,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ANassauGoneWildGameMode_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ANassauGoneWildGameMode_Statics::ClassParams = {
	&ANassauGoneWildGameMode::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008003ADu,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ANassauGoneWildGameMode_Statics::Class_MetaDataParams), Z_Construct_UClass_ANassauGoneWildGameMode_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_ANassauGoneWildGameMode()
{
	if (!Z_Registration_Info_UClass_ANassauGoneWildGameMode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ANassauGoneWildGameMode.OuterSingleton, Z_Construct_UClass_ANassauGoneWildGameMode_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ANassauGoneWildGameMode.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(ANassauGoneWildGameMode);
ANassauGoneWildGameMode::~ANassauGoneWildGameMode() {}
// ********** End Class ANassauGoneWildGameMode ****************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildGameMode_h__Script_NassauGoneWild_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ANassauGoneWildGameMode, ANassauGoneWildGameMode::StaticClass, TEXT("ANassauGoneWildGameMode"), &Z_Registration_Info_UClass_ANassauGoneWildGameMode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ANassauGoneWildGameMode), 3547382797U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildGameMode_h__Script_NassauGoneWild_4158405512(TEXT("/Script/NassauGoneWild"),
	Z_CompiledInDeferFile_FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildGameMode_h__Script_NassauGoneWild_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildGameMode_h__Script_NassauGoneWild_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
