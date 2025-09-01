// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "NassauGoneWildCharacter.h"

#ifdef NASSAUGONEWILD_NassauGoneWildCharacter_generated_h
#error "NassauGoneWildCharacter.generated.h already included, missing '#pragma once' in NassauGoneWildCharacter.h"
#endif
#define NASSAUGONEWILD_NassauGoneWildCharacter_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class ANassauGoneWildCharacter *************************************************
#define FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execDoJumpEnd); \
	DECLARE_FUNCTION(execDoJumpStart); \
	DECLARE_FUNCTION(execDoLook); \
	DECLARE_FUNCTION(execDoMove);


NASSAUGONEWILD_API UClass* Z_Construct_UClass_ANassauGoneWildCharacter_NoRegister();

#define FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesANassauGoneWildCharacter(); \
	friend struct Z_Construct_UClass_ANassauGoneWildCharacter_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend NASSAUGONEWILD_API UClass* Z_Construct_UClass_ANassauGoneWildCharacter_NoRegister(); \
public: \
	DECLARE_CLASS2(ANassauGoneWildCharacter, ACharacter, COMPILED_IN_FLAGS(CLASS_Abstract | CLASS_Config), CASTCLASS_None, TEXT("/Script/NassauGoneWild"), Z_Construct_UClass_ANassauGoneWildCharacter_NoRegister) \
	DECLARE_SERIALIZER(ANassauGoneWildCharacter)


#define FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ANassauGoneWildCharacter(ANassauGoneWildCharacter&&) = delete; \
	ANassauGoneWildCharacter(const ANassauGoneWildCharacter&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ANassauGoneWildCharacter); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ANassauGoneWildCharacter); \
	DEFINE_ABSTRACT_DEFAULT_CONSTRUCTOR_CALL(ANassauGoneWildCharacter) \
	NO_API virtual ~ANassauGoneWildCharacter();


#define FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_21_PROLOG
#define FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_INCLASS_NO_PURE_DECLS \
	FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h_24_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ANassauGoneWildCharacter;

// ********** End Class ANassauGoneWildCharacter ***************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_repos_nassaugonewild_NassauGoneWild_Source_NassauGoneWild_NassauGoneWildCharacter_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
