// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "CommonActivatableWidget/ActivatableWidget_CharacterEquipment.h"

#ifdef PUBG_ActivatableWidget_CharacterEquipment_generated_h
#error "ActivatableWidget_CharacterEquipment.generated.h already included, missing '#pragma once' in ActivatableWidget_CharacterEquipment.h"
#endif
#define PUBG_ActivatableWidget_CharacterEquipment_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class UActivatableWidget_CharacterEquipment ************************************
#define FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execOnInventoryChangedHandler); \
	DECLARE_FUNCTION(execOnWeaponAttachmentsChangedHandler); \
	DECLARE_FUNCTION(execSetPreviewYaw); \
	DECLARE_FUNCTION(execAddPreviewYaw);


PUBG_API UClass* Z_Construct_UClass_UActivatableWidget_CharacterEquipment_NoRegister();

#define FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUActivatableWidget_CharacterEquipment(); \
	friend struct Z_Construct_UClass_UActivatableWidget_CharacterEquipment_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend PUBG_API UClass* Z_Construct_UClass_UActivatableWidget_CharacterEquipment_NoRegister(); \
public: \
	DECLARE_CLASS2(UActivatableWidget_CharacterEquipment, UBaseCommonActivatableWidget, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/PUBG"), Z_Construct_UClass_UActivatableWidget_CharacterEquipment_NoRegister) \
	DECLARE_SERIALIZER(UActivatableWidget_CharacterEquipment)


#define FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UActivatableWidget_CharacterEquipment(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	UActivatableWidget_CharacterEquipment(UActivatableWidget_CharacterEquipment&&) = delete; \
	UActivatableWidget_CharacterEquipment(const UActivatableWidget_CharacterEquipment&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UActivatableWidget_CharacterEquipment); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UActivatableWidget_CharacterEquipment); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UActivatableWidget_CharacterEquipment) \
	NO_API virtual ~UActivatableWidget_CharacterEquipment();


#define FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_18_PROLOG
#define FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_INCLASS_NO_PURE_DECLS \
	FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h_21_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UActivatableWidget_CharacterEquipment;

// ********** End Class UActivatableWidget_CharacterEquipment **************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_PUBG_Source_PUBG_Public_CommonActivatableWidget_ActivatableWidget_CharacterEquipment_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
