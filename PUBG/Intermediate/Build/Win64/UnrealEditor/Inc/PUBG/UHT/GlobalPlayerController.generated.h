// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "PlayerController/GlobalPlayerController.h"

#ifdef PUBG_GlobalPlayerController_generated_h
#error "GlobalPlayerController.generated.h already included, missing '#pragma once' in GlobalPlayerController.h"
#endif
#define PUBG_GlobalPlayerController_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

class USoundBase;
enum class EKillMessageRole : uint8;
struct FSessionSearchResultInfo;

// ********** Begin Class AGlobalPlayerController **************************************************
#define FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_RPC_WRAPPERS_NO_PURE_DECLS \
	virtual void Server_SetPlayerName_Implementation(const FString& InPlayerName); \
	virtual void Server_RequestTransferLeader_Implementation(int32 PlayerId); \
	virtual void Server_RequestStartMatch_Implementation(); \
	virtual void Server_RequestReturnToLobby_Implementation(); \
	virtual void Server_RequestLeaveMatchWait_Implementation(); \
	virtual void Server_RequestKickPlayer_Implementation(int32 PlayerId); \
	virtual void Client_ZombieKillMessage_Implementation(const FString& WeaponName, int32 KillCount); \
	virtual void Client_TravelToAddress_Implementation(const FString& ConnectString); \
	virtual void Client_SystemMessage_Implementation(const FString& Message); \
	virtual void Client_ReturnToOwnLobby_Implementation(const FString& Reason); \
	virtual void Client_PlaySoundAtLocation_Implementation(USoundBase* Sound, FVector Location); \
	virtual void Client_MatchmakingStarted_Implementation(float CountdownDuration); \
	virtual void Client_MatchmakingEnded_Implementation(); \
	virtual void Client_MatchResult_Implementation(bool bWinner); \
	virtual void Client_KillMessage_Implementation(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, int32 KillCount, EKillMessageRole InRole, bool bZoneDeath); \
	virtual void Client_EnterMatchWaiting_Implementation(int32 AliveTeammates); \
	virtual void Client_ArmLobbyWaitingRoom_Implementation(); \
	DECLARE_FUNCTION(execHandleRejoinFindComplete); \
	DECLARE_FUNCTION(execServer_SetPlayerName); \
	DECLARE_FUNCTION(execServer_RequestTransferLeader); \
	DECLARE_FUNCTION(execServer_RequestStartMatch); \
	DECLARE_FUNCTION(execServer_RequestReturnToLobby); \
	DECLARE_FUNCTION(execServer_RequestLeaveMatchWait); \
	DECLARE_FUNCTION(execServer_RequestKickPlayer); \
	DECLARE_FUNCTION(execClient_ZombieKillMessage); \
	DECLARE_FUNCTION(execClient_TravelToAddress); \
	DECLARE_FUNCTION(execClient_SystemMessage); \
	DECLARE_FUNCTION(execClient_ReturnToOwnLobby); \
	DECLARE_FUNCTION(execClient_PlaySoundAtLocation); \
	DECLARE_FUNCTION(execClient_MatchmakingStarted); \
	DECLARE_FUNCTION(execClient_MatchmakingEnded); \
	DECLARE_FUNCTION(execClient_MatchResult); \
	DECLARE_FUNCTION(execClient_KillMessage); \
	DECLARE_FUNCTION(execClient_EnterMatchWaiting); \
	DECLARE_FUNCTION(execClient_ArmLobbyWaitingRoom);


#define FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_CALLBACK_WRAPPERS
PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerController_NoRegister();

#define FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesAGlobalPlayerController(); \
	friend struct Z_Construct_UClass_AGlobalPlayerController_Statics; \
	static UClass* GetPrivateStaticClass(); \
	friend PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerController_NoRegister(); \
public: \
	DECLARE_CLASS2(AGlobalPlayerController, APlayerController, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/PUBG"), Z_Construct_UClass_AGlobalPlayerController_NoRegister) \
	DECLARE_SERIALIZER(AGlobalPlayerController)


#define FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API AGlobalPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	AGlobalPlayerController(AGlobalPlayerController&&) = delete; \
	AGlobalPlayerController(const AGlobalPlayerController&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, AGlobalPlayerController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(AGlobalPlayerController); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(AGlobalPlayerController) \
	NO_API virtual ~AGlobalPlayerController();


#define FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_27_PROLOG
#define FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_CALLBACK_WRAPPERS \
	FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_INCLASS_NO_PURE_DECLS \
	FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h_30_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class AGlobalPlayerController;

// ********** End Class AGlobalPlayerController ****************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h

// ********** Begin Enum EDeathSpectatePhase *******************************************************
#define FOREACH_ENUM_EDEATHSPECTATEPHASE(op) \
	op(EDeathSpectatePhase::None) \
	op(EDeathSpectatePhase::DeathCam) \
	op(EDeathSpectatePhase::Spectating) 

enum class EDeathSpectatePhase : uint8;
template<> struct TIsUEnumClass<EDeathSpectatePhase> { enum { Value = true }; };
template<> PUBG_API UEnum* StaticEnum<EDeathSpectatePhase>();
// ********** End Enum EDeathSpectatePhase *********************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
