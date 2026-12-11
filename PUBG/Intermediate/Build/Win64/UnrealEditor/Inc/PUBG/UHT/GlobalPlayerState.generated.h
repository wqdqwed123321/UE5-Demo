// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "PlayerState/GlobalPlayerState.h"

#ifdef PUBG_GlobalPlayerState_generated_h
#error "GlobalPlayerState.generated.h already included, missing '#pragma once' in GlobalPlayerState.h"
#endif
#define PUBG_GlobalPlayerState_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

enum class EKillFeedType : uint8;
struct FGuid;

// ********** Begin Delegate FOnPlayerReadyChanged *************************************************
#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_17_DELEGATE \
PUBG_API void FOnPlayerReadyChanged_DelegateWrapper(const FMulticastScriptDelegate& OnPlayerReadyChanged, bool bReady);


// ********** End Delegate FOnPlayerReadyChanged ***************************************************

// ********** Begin Class AGlobalPlayerState *******************************************************
#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_RPC_WRAPPERS_NO_PURE_DECLS \
	virtual void Server_SetMapMarker_Implementation(FVector const& InLocation); \
	virtual void Server_SendChatMessage_Implementation(const FString& Message); \
	virtual void Server_ClearMapMarker_Implementation(); \
	virtual void ServerSetReady_Implementation(bool bNewReady); \
	virtual void ServerSetPartyID_Implementation(FGuid const& InPartyID); \
	virtual void Multicast_SystemMessage_Implementation(const FString& Message); \
	virtual void Multicast_KillFeed_Implementation(const FString& KillerName, const FString& VictimName, EKillFeedType FeedType, bool bZoneDeath); \
	virtual void Multicast_ChatMessage_Implementation(const FString& SenderName, const FString& Message); \
	DECLARE_FUNCTION(execOnRep_bReady); \
	DECLARE_FUNCTION(execOnRep_PartyID); \
	DECLARE_FUNCTION(execServer_SetMapMarker); \
	DECLARE_FUNCTION(execServer_SendChatMessage); \
	DECLARE_FUNCTION(execServer_ClearMapMarker); \
	DECLARE_FUNCTION(execServerSetReady); \
	DECLARE_FUNCTION(execServerSetPartyID); \
	DECLARE_FUNCTION(execMulticast_SystemMessage); \
	DECLARE_FUNCTION(execMulticast_KillFeed); \
	DECLARE_FUNCTION(execMulticast_ChatMessage);


#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_CALLBACK_WRAPPERS
PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerState_NoRegister();

#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesAGlobalPlayerState(); \
	friend struct Z_Construct_UClass_AGlobalPlayerState_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerState_NoRegister(); \
public: \
	DECLARE_CLASS2(AGlobalPlayerState, APlayerState, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/PUBG"), Z_Construct_UClass_AGlobalPlayerState_NoRegister) \
	DECLARE_SERIALIZER(AGlobalPlayerState) \
	virtual UObject* _getUObject() const override { return const_cast<AGlobalPlayerState*>(this); } \
	enum class ENetFields_Private : uint16 \
	{ \
		NETFIELD_REP_START=(uint16)((int32)Super::ENetFields_Private::NETFIELD_REP_END + (int32)1), \
		MapMarker=NETFIELD_REP_START, \
		PartyID, \
		TeamId, \
		bIsPartyLeader, \
		bReady, \
		NETFIELD_REP_END=bReady	}; \
	DECLARE_VALIDATE_GENERATED_REP_ENUMS(NO_API)


#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	AGlobalPlayerState(AGlobalPlayerState&&) = delete; \
	AGlobalPlayerState(const AGlobalPlayerState&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, AGlobalPlayerState); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(AGlobalPlayerState); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(AGlobalPlayerState) \
	NO_API virtual ~AGlobalPlayerState();


#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_19_PROLOG
#define FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_CALLBACK_WRAPPERS \
	FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_INCLASS_NO_PURE_DECLS \
	FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h_22_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class AGlobalPlayerState;

// ********** End Class AGlobalPlayerState *********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
