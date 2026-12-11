// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "PlayerController/GlobalPlayerController.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeGlobalPlayerController() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UClass* Z_Construct_UClass_UClass();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
ENGINE_API UClass* Z_Construct_UClass_APlayerController();
ENGINE_API UClass* Z_Construct_UClass_USoundBase_NoRegister();
ENHANCEDINPUT_API UClass* Z_Construct_UClass_UInputMappingContext_NoRegister();
PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerController();
PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerController_NoRegister();
PUBG_API UClass* Z_Construct_UClass_APlayerCharacter_NoRegister();
PUBG_API UClass* Z_Construct_UClass_ASpectatorCameraActor_NoRegister();
PUBG_API UClass* Z_Construct_UClass_UBaseCommonActivatableWidget_NoRegister();
PUBG_API UClass* Z_Construct_UClass_UGameCommonUserWidget_NoRegister();
PUBG_API UEnum* Z_Construct_UEnum_PUBG_EDeathSpectatePhase();
PUBG_API UEnum* Z_Construct_UEnum_PUBG_EKillMessageRole();
PUBG_API UScriptStruct* Z_Construct_UScriptStruct_FSessionSearchResultInfo();
UPackage* Z_Construct_UPackage__Script_PUBG();
// ********** End Cross Module References **********************************************************

// ********** Begin Enum EDeathSpectatePhase *******************************************************
static FEnumRegistrationInfo Z_Registration_Info_UEnum_EDeathSpectatePhase;
static UEnum* EDeathSpectatePhase_StaticEnum()
{
	if (!Z_Registration_Info_UEnum_EDeathSpectatePhase.OuterSingleton)
	{
		Z_Registration_Info_UEnum_EDeathSpectatePhase.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_PUBG_EDeathSpectatePhase, (UObject*)Z_Construct_UPackage__Script_PUBG(), TEXT("EDeathSpectatePhase"));
	}
	return Z_Registration_Info_UEnum_EDeathSpectatePhase.OuterSingleton;
}
template<> PUBG_API UEnum* StaticEnum<EDeathSpectatePhase>()
{
	return EDeathSpectatePhase_StaticEnum();
}
struct Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Enum_MetaDataParams[] = {
		{ "DeathCam.DisplayName", "DeathCam" },
		{ "DeathCam.Name", "EDeathSpectatePhase::DeathCam" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
		{ "None.DisplayName", "None" },
		{ "None.Name", "EDeathSpectatePhase::None" },
		{ "Spectating.DisplayName", "Spectating" },
		{ "Spectating.Name", "EDeathSpectatePhase::Spectating" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EDeathSpectatePhase::None", (int64)EDeathSpectatePhase::None },
		{ "EDeathSpectatePhase::DeathCam", (int64)EDeathSpectatePhase::DeathCam },
		{ "EDeathSpectatePhase::Spectating", (int64)EDeathSpectatePhase::Spectating },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
};
const UECodeGen_Private::FEnumParams Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics::EnumParams = {
	(UObject*(*)())Z_Construct_UPackage__Script_PUBG,
	nullptr,
	"EDeathSpectatePhase",
	"EDeathSpectatePhase",
	Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics::Enum_MetaDataParams), Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics::Enum_MetaDataParams)
};
UEnum* Z_Construct_UEnum_PUBG_EDeathSpectatePhase()
{
	if (!Z_Registration_Info_UEnum_EDeathSpectatePhase.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(Z_Registration_Info_UEnum_EDeathSpectatePhase.InnerSingleton, Z_Construct_UEnum_PUBG_EDeathSpectatePhase_Statics::EnumParams);
	}
	return Z_Registration_Info_UEnum_EDeathSpectatePhase.InnerSingleton;
}
// ********** End Enum EDeathSpectatePhase *********************************************************

// ********** Begin Class AGlobalPlayerController Function Client_ArmLobbyWaitingRoom **************
static FName NAME_AGlobalPlayerController_Client_ArmLobbyWaitingRoom = FName(TEXT("Client_ArmLobbyWaitingRoom"));
void AGlobalPlayerController::Client_ArmLobbyWaitingRoom()
{
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_ArmLobbyWaitingRoom);
	ProcessEvent(Func,NULL);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_ArmLobbyWaitingRoom", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_ArmLobbyWaitingRoom)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_ArmLobbyWaitingRoom_Implementation();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_ArmLobbyWaitingRoom ****************

// ********** Begin Class AGlobalPlayerController Function Client_EnterMatchWaiting ****************
struct GlobalPlayerController_eventClient_EnterMatchWaiting_Parms
{
	int32 AliveTeammates;
};
static FName NAME_AGlobalPlayerController_Client_EnterMatchWaiting = FName(TEXT("Client_EnterMatchWaiting"));
void AGlobalPlayerController::Client_EnterMatchWaiting(int32 AliveTeammates)
{
	GlobalPlayerController_eventClient_EnterMatchWaiting_Parms Parms;
	Parms.AliveTeammates=AliveTeammates;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_EnterMatchWaiting);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_AliveTeammates;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::NewProp_AliveTeammates = { "AliveTeammates", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_EnterMatchWaiting_Parms, AliveTeammates), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::NewProp_AliveTeammates,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_EnterMatchWaiting", Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_EnterMatchWaiting_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_EnterMatchWaiting_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_EnterMatchWaiting)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_AliveTeammates);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_EnterMatchWaiting_Implementation(Z_Param_AliveTeammates);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_EnterMatchWaiting ******************

// ********** Begin Class AGlobalPlayerController Function Client_KillMessage **********************
struct GlobalPlayerController_eventClient_KillMessage_Parms
{
	FString KillerName;
	FString VictimName;
	FString WeaponName;
	bool bKnock;
	bool bFriendlyFire;
	int32 KillCount;
	EKillMessageRole InRole;
	bool bZoneDeath;
};
static FName NAME_AGlobalPlayerController_Client_KillMessage = FName(TEXT("Client_KillMessage"));
void AGlobalPlayerController::Client_KillMessage(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, int32 KillCount, EKillMessageRole InRole, bool bZoneDeath)
{
	GlobalPlayerController_eventClient_KillMessage_Parms Parms;
	Parms.KillerName=KillerName;
	Parms.VictimName=VictimName;
	Parms.WeaponName=WeaponName;
	Parms.bKnock=bKnock ? true : false;
	Parms.bFriendlyFire=bFriendlyFire ? true : false;
	Parms.KillCount=KillCount;
	Parms.InRole=InRole;
	Parms.bZoneDeath=bZoneDeath ? true : false;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_KillMessage);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_KillerName_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_VictimName_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WeaponName_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_KillerName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_VictimName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_WeaponName;
	static void NewProp_bKnock_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bKnock;
	static void NewProp_bFriendlyFire_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bFriendlyFire;
	static const UECodeGen_Private::FIntPropertyParams NewProp_KillCount;
	static const UECodeGen_Private::FBytePropertyParams NewProp_InRole_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_InRole;
	static void NewProp_bZoneDeath_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bZoneDeath;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_KillerName = { "KillerName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_KillMessage_Parms, KillerName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_KillerName_MetaData), NewProp_KillerName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_VictimName = { "VictimName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_KillMessage_Parms, VictimName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_VictimName_MetaData), NewProp_VictimName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_WeaponName = { "WeaponName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_KillMessage_Parms, WeaponName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WeaponName_MetaData), NewProp_WeaponName_MetaData) };
void Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bKnock_SetBit(void* Obj)
{
	((GlobalPlayerController_eventClient_KillMessage_Parms*)Obj)->bKnock = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bKnock = { "bKnock", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerController_eventClient_KillMessage_Parms), &Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bKnock_SetBit, METADATA_PARAMS(0, nullptr) };
void Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bFriendlyFire_SetBit(void* Obj)
{
	((GlobalPlayerController_eventClient_KillMessage_Parms*)Obj)->bFriendlyFire = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bFriendlyFire = { "bFriendlyFire", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerController_eventClient_KillMessage_Parms), &Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bFriendlyFire_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_KillCount = { "KillCount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_KillMessage_Parms, KillCount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_InRole_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_InRole = { "InRole", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_KillMessage_Parms, InRole), Z_Construct_UEnum_PUBG_EKillMessageRole, METADATA_PARAMS(0, nullptr) }; // 470993802
void Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bZoneDeath_SetBit(void* Obj)
{
	((GlobalPlayerController_eventClient_KillMessage_Parms*)Obj)->bZoneDeath = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bZoneDeath = { "bZoneDeath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerController_eventClient_KillMessage_Parms), &Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bZoneDeath_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_KillerName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_VictimName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_WeaponName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bKnock,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bFriendlyFire,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_KillCount,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_InRole_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_InRole,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::NewProp_bZoneDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_KillMessage", Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_KillMessage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020C40, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_KillMessage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_KillMessage)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_KillerName);
	P_GET_PROPERTY(FStrProperty,Z_Param_VictimName);
	P_GET_PROPERTY(FStrProperty,Z_Param_WeaponName);
	P_GET_UBOOL(Z_Param_bKnock);
	P_GET_UBOOL(Z_Param_bFriendlyFire);
	P_GET_PROPERTY(FIntProperty,Z_Param_KillCount);
	P_GET_ENUM(EKillMessageRole,Z_Param_InRole);
	P_GET_UBOOL(Z_Param_bZoneDeath);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_KillMessage_Implementation(Z_Param_KillerName,Z_Param_VictimName,Z_Param_WeaponName,Z_Param_bKnock,Z_Param_bFriendlyFire,Z_Param_KillCount,EKillMessageRole(Z_Param_InRole),Z_Param_bZoneDeath);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_KillMessage ************************

// ********** Begin Class AGlobalPlayerController Function Client_MatchmakingEnded *****************
static FName NAME_AGlobalPlayerController_Client_MatchmakingEnded = FName(TEXT("Client_MatchmakingEnded"));
void AGlobalPlayerController::Client_MatchmakingEnded()
{
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_MatchmakingEnded);
	ProcessEvent(Func,NULL);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_MatchmakingEnded", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_MatchmakingEnded)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_MatchmakingEnded_Implementation();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_MatchmakingEnded *******************

// ********** Begin Class AGlobalPlayerController Function Client_MatchmakingStarted ***************
struct GlobalPlayerController_eventClient_MatchmakingStarted_Parms
{
	float CountdownDuration;
};
static FName NAME_AGlobalPlayerController_Client_MatchmakingStarted = FName(TEXT("Client_MatchmakingStarted"));
void AGlobalPlayerController::Client_MatchmakingStarted(float CountdownDuration)
{
	GlobalPlayerController_eventClient_MatchmakingStarted_Parms Parms;
	Parms.CountdownDuration=CountdownDuration;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_MatchmakingStarted);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFloatPropertyParams NewProp_CountdownDuration;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::NewProp_CountdownDuration = { "CountdownDuration", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_MatchmakingStarted_Parms, CountdownDuration), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::NewProp_CountdownDuration,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_MatchmakingStarted", Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_MatchmakingStarted_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_MatchmakingStarted_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_MatchmakingStarted)
{
	P_GET_PROPERTY(FFloatProperty,Z_Param_CountdownDuration);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_MatchmakingStarted_Implementation(Z_Param_CountdownDuration);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_MatchmakingStarted *****************

// ********** Begin Class AGlobalPlayerController Function Client_MatchResult **********************
struct GlobalPlayerController_eventClient_MatchResult_Parms
{
	bool bWinner;
};
static FName NAME_AGlobalPlayerController_Client_MatchResult = FName(TEXT("Client_MatchResult"));
void AGlobalPlayerController::Client_MatchResult(bool bWinner)
{
	GlobalPlayerController_eventClient_MatchResult_Parms Parms;
	Parms.bWinner=bWinner ? true : false;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_MatchResult);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bWinner_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bWinner;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::NewProp_bWinner_SetBit(void* Obj)
{
	((GlobalPlayerController_eventClient_MatchResult_Parms*)Obj)->bWinner = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::NewProp_bWinner = { "bWinner", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerController_eventClient_MatchResult_Parms), &Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::NewProp_bWinner_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::NewProp_bWinner,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_MatchResult", Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_MatchResult_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_MatchResult_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_MatchResult)
{
	P_GET_UBOOL(Z_Param_bWinner);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_MatchResult_Implementation(Z_Param_bWinner);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_MatchResult ************************

// ********** Begin Class AGlobalPlayerController Function Client_PlaySoundAtLocation **************
struct GlobalPlayerController_eventClient_PlaySoundAtLocation_Parms
{
	USoundBase* Sound;
	FVector Location;
};
static FName NAME_AGlobalPlayerController_Client_PlaySoundAtLocation = FName(TEXT("Client_PlaySoundAtLocation"));
void AGlobalPlayerController::Client_PlaySoundAtLocation(USoundBase* Sound, FVector Location)
{
	GlobalPlayerController_eventClient_PlaySoundAtLocation_Parms Parms;
	Parms.Sound=Sound;
	Parms.Location=Location;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_PlaySoundAtLocation);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Sound;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Location;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::NewProp_Sound = { "Sound", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_PlaySoundAtLocation_Parms, Sound), Z_Construct_UClass_USoundBase_NoRegister, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::NewProp_Location = { "Location", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_PlaySoundAtLocation_Parms, Location), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::NewProp_Sound,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::NewProp_Location,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_PlaySoundAtLocation", Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_PlaySoundAtLocation_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01820C40, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_PlaySoundAtLocation_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_PlaySoundAtLocation)
{
	P_GET_OBJECT(USoundBase,Z_Param_Sound);
	P_GET_STRUCT(FVector,Z_Param_Location);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_PlaySoundAtLocation_Implementation(Z_Param_Sound,Z_Param_Location);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_PlaySoundAtLocation ****************

// ********** Begin Class AGlobalPlayerController Function Client_ReturnToOwnLobby *****************
struct GlobalPlayerController_eventClient_ReturnToOwnLobby_Parms
{
	FString Reason;
};
static FName NAME_AGlobalPlayerController_Client_ReturnToOwnLobby = FName(TEXT("Client_ReturnToOwnLobby"));
void AGlobalPlayerController::Client_ReturnToOwnLobby(const FString& Reason)
{
	GlobalPlayerController_eventClient_ReturnToOwnLobby_Parms Parms;
	Parms.Reason=Reason;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_ReturnToOwnLobby);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Reason_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_Reason;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::NewProp_Reason = { "Reason", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_ReturnToOwnLobby_Parms, Reason), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Reason_MetaData), NewProp_Reason_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::NewProp_Reason,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_ReturnToOwnLobby", Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_ReturnToOwnLobby_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_ReturnToOwnLobby_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_ReturnToOwnLobby)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_Reason);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_ReturnToOwnLobby_Implementation(Z_Param_Reason);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_ReturnToOwnLobby *******************

// ********** Begin Class AGlobalPlayerController Function Client_SystemMessage ********************
struct GlobalPlayerController_eventClient_SystemMessage_Parms
{
	FString Message;
};
static FName NAME_AGlobalPlayerController_Client_SystemMessage = FName(TEXT("Client_SystemMessage"));
void AGlobalPlayerController::Client_SystemMessage(const FString& Message)
{
	GlobalPlayerController_eventClient_SystemMessage_Parms Parms;
	Parms.Message=Message;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_SystemMessage);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Message_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_Message;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::NewProp_Message = { "Message", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_SystemMessage_Parms, Message), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Message_MetaData), NewProp_Message_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::NewProp_Message,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_SystemMessage", Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_SystemMessage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_SystemMessage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_SystemMessage)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_Message);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_SystemMessage_Implementation(Z_Param_Message);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_SystemMessage **********************

// ********** Begin Class AGlobalPlayerController Function Client_TravelToAddress ******************
struct GlobalPlayerController_eventClient_TravelToAddress_Parms
{
	FString ConnectString;
};
static FName NAME_AGlobalPlayerController_Client_TravelToAddress = FName(TEXT("Client_TravelToAddress"));
void AGlobalPlayerController::Client_TravelToAddress(const FString& ConnectString)
{
	GlobalPlayerController_eventClient_TravelToAddress_Parms Parms;
	Parms.ConnectString=ConnectString;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_TravelToAddress);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ConnectString_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_ConnectString;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::NewProp_ConnectString = { "ConnectString", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_TravelToAddress_Parms, ConnectString), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ConnectString_MetaData), NewProp_ConnectString_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::NewProp_ConnectString,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_TravelToAddress", Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_TravelToAddress_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_TravelToAddress_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_TravelToAddress)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_ConnectString);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_TravelToAddress_Implementation(Z_Param_ConnectString);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_TravelToAddress ********************

// ********** Begin Class AGlobalPlayerController Function Client_ZombieKillMessage ****************
struct GlobalPlayerController_eventClient_ZombieKillMessage_Parms
{
	FString WeaponName;
	int32 KillCount;
};
static FName NAME_AGlobalPlayerController_Client_ZombieKillMessage = FName(TEXT("Client_ZombieKillMessage"));
void AGlobalPlayerController::Client_ZombieKillMessage(const FString& WeaponName, int32 KillCount)
{
	GlobalPlayerController_eventClient_ZombieKillMessage_Parms Parms;
	Parms.WeaponName=WeaponName;
	Parms.KillCount=KillCount;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Client_ZombieKillMessage);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_WeaponName_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_WeaponName;
	static const UECodeGen_Private::FIntPropertyParams NewProp_KillCount;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::NewProp_WeaponName = { "WeaponName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_ZombieKillMessage_Parms, WeaponName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_WeaponName_MetaData), NewProp_WeaponName_MetaData) };
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::NewProp_KillCount = { "KillCount", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventClient_ZombieKillMessage_Parms, KillCount), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::NewProp_WeaponName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::NewProp_KillCount,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Client_ZombieKillMessage", Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::PropPointers), sizeof(GlobalPlayerController_eventClient_ZombieKillMessage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventClient_ZombieKillMessage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execClient_ZombieKillMessage)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_WeaponName);
	P_GET_PROPERTY(FIntProperty,Z_Param_KillCount);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Client_ZombieKillMessage_Implementation(Z_Param_WeaponName,Z_Param_KillCount);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Client_ZombieKillMessage ******************

// ********** Begin Class AGlobalPlayerController Function HandleRejoinFindComplete ****************
struct Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics
{
	struct GlobalPlayerController_eventHandleRejoinFindComplete_Parms
	{
		TArray<FSessionSearchResultInfo> Sessions;
		bool bSuccess;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Sessions_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_Sessions_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Sessions;
	static void NewProp_bSuccess_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bSuccess;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_Sessions_Inner = { "Sessions", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, Z_Construct_UScriptStruct_FSessionSearchResultInfo, METADATA_PARAMS(0, nullptr) }; // 1355810549
const UECodeGen_Private::FArrayPropertyParams Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_Sessions = { "Sessions", nullptr, (EPropertyFlags)0x0010000008000182, UECodeGen_Private::EPropertyGenFlags::Array, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventHandleRejoinFindComplete_Parms, Sessions), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Sessions_MetaData), NewProp_Sessions_MetaData) }; // 1355810549
void Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_bSuccess_SetBit(void* Obj)
{
	((GlobalPlayerController_eventHandleRejoinFindComplete_Parms*)Obj)->bSuccess = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_bSuccess = { "bSuccess", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerController_eventHandleRejoinFindComplete_Parms), &Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_bSuccess_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_Sessions_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_Sessions,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::NewProp_bSuccess,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "HandleRejoinFindComplete", Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::PropPointers), sizeof(Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::GlobalPlayerController_eventHandleRejoinFindComplete_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00440401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::GlobalPlayerController_eventHandleRejoinFindComplete_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execHandleRejoinFindComplete)
{
	P_GET_TARRAY_REF(FSessionSearchResultInfo,Z_Param_Out_Sessions);
	P_GET_UBOOL(Z_Param_bSuccess);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->HandleRejoinFindComplete(Z_Param_Out_Sessions,Z_Param_bSuccess);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function HandleRejoinFindComplete ******************

// ********** Begin Class AGlobalPlayerController Function Server_RequestKickPlayer ****************
struct GlobalPlayerController_eventServer_RequestKickPlayer_Parms
{
	int32 PlayerId;
};
static FName NAME_AGlobalPlayerController_Server_RequestKickPlayer = FName(TEXT("Server_RequestKickPlayer"));
void AGlobalPlayerController::Server_RequestKickPlayer(int32 PlayerId)
{
	GlobalPlayerController_eventServer_RequestKickPlayer_Parms Parms;
	Parms.PlayerId=PlayerId;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Server_RequestKickPlayer);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_PlayerId;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::NewProp_PlayerId = { "PlayerId", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventServer_RequestKickPlayer_Parms, PlayerId), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::NewProp_PlayerId,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Server_RequestKickPlayer", Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::PropPointers), sizeof(GlobalPlayerController_eventServer_RequestKickPlayer_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventServer_RequestKickPlayer_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execServer_RequestKickPlayer)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_PlayerId);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_RequestKickPlayer_Implementation(Z_Param_PlayerId);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Server_RequestKickPlayer ******************

// ********** Begin Class AGlobalPlayerController Function Server_RequestLeaveMatchWait ************
static FName NAME_AGlobalPlayerController_Server_RequestLeaveMatchWait = FName(TEXT("Server_RequestLeaveMatchWait"));
void AGlobalPlayerController::Server_RequestLeaveMatchWait()
{
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Server_RequestLeaveMatchWait);
	ProcessEvent(Func,NULL);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Server_RequestLeaveMatchWait", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execServer_RequestLeaveMatchWait)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_RequestLeaveMatchWait_Implementation();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Server_RequestLeaveMatchWait **************

// ********** Begin Class AGlobalPlayerController Function Server_RequestReturnToLobby *************
static FName NAME_AGlobalPlayerController_Server_RequestReturnToLobby = FName(TEXT("Server_RequestReturnToLobby"));
void AGlobalPlayerController::Server_RequestReturnToLobby()
{
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Server_RequestReturnToLobby);
	ProcessEvent(Func,NULL);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Server_RequestReturnToLobby", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execServer_RequestReturnToLobby)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_RequestReturnToLobby_Implementation();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Server_RequestReturnToLobby ***************

// ********** Begin Class AGlobalPlayerController Function Server_RequestStartMatch ****************
static FName NAME_AGlobalPlayerController_Server_RequestStartMatch = FName(TEXT("Server_RequestStartMatch"));
void AGlobalPlayerController::Server_RequestStartMatch()
{
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Server_RequestStartMatch);
	ProcessEvent(Func,NULL);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Server_RequestStartMatch", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execServer_RequestStartMatch)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_RequestStartMatch_Implementation();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Server_RequestStartMatch ******************

// ********** Begin Class AGlobalPlayerController Function Server_RequestTransferLeader ************
struct GlobalPlayerController_eventServer_RequestTransferLeader_Parms
{
	int32 PlayerId;
};
static FName NAME_AGlobalPlayerController_Server_RequestTransferLeader = FName(TEXT("Server_RequestTransferLeader"));
void AGlobalPlayerController::Server_RequestTransferLeader(int32 PlayerId)
{
	GlobalPlayerController_eventServer_RequestTransferLeader_Parms Parms;
	Parms.PlayerId=PlayerId;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Server_RequestTransferLeader);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FIntPropertyParams NewProp_PlayerId;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FIntPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::NewProp_PlayerId = { "PlayerId", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Int, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventServer_RequestTransferLeader_Parms, PlayerId), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::NewProp_PlayerId,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Server_RequestTransferLeader", Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::PropPointers), sizeof(GlobalPlayerController_eventServer_RequestTransferLeader_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventServer_RequestTransferLeader_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execServer_RequestTransferLeader)
{
	P_GET_PROPERTY(FIntProperty,Z_Param_PlayerId);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_RequestTransferLeader_Implementation(Z_Param_PlayerId);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Server_RequestTransferLeader **************

// ********** Begin Class AGlobalPlayerController Function Server_SetPlayerName ********************
struct GlobalPlayerController_eventServer_SetPlayerName_Parms
{
	FString InPlayerName;
};
static FName NAME_AGlobalPlayerController_Server_SetPlayerName = FName(TEXT("Server_SetPlayerName"));
void AGlobalPlayerController::Server_SetPlayerName(const FString& InPlayerName)
{
	GlobalPlayerController_eventServer_SetPlayerName_Parms Parms;
	Parms.InPlayerName=InPlayerName;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerController_Server_SetPlayerName);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InPlayerName_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_InPlayerName;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::NewProp_InPlayerName = { "InPlayerName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerController_eventServer_SetPlayerName_Parms, InPlayerName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InPlayerName_MetaData), NewProp_InPlayerName_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::NewProp_InPlayerName,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerController, nullptr, "Server_SetPlayerName", Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::PropPointers), sizeof(GlobalPlayerController_eventServer_SetPlayerName_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerController_eventServer_SetPlayerName_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerController::execServer_SetPlayerName)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_InPlayerName);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_SetPlayerName_Implementation(Z_Param_InPlayerName);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerController Function Server_SetPlayerName **********************

// ********** Begin Class AGlobalPlayerController **************************************************
void AGlobalPlayerController::StaticRegisterNativesAGlobalPlayerController()
{
	UClass* Class = AGlobalPlayerController::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "Client_ArmLobbyWaitingRoom", &AGlobalPlayerController::execClient_ArmLobbyWaitingRoom },
		{ "Client_EnterMatchWaiting", &AGlobalPlayerController::execClient_EnterMatchWaiting },
		{ "Client_KillMessage", &AGlobalPlayerController::execClient_KillMessage },
		{ "Client_MatchmakingEnded", &AGlobalPlayerController::execClient_MatchmakingEnded },
		{ "Client_MatchmakingStarted", &AGlobalPlayerController::execClient_MatchmakingStarted },
		{ "Client_MatchResult", &AGlobalPlayerController::execClient_MatchResult },
		{ "Client_PlaySoundAtLocation", &AGlobalPlayerController::execClient_PlaySoundAtLocation },
		{ "Client_ReturnToOwnLobby", &AGlobalPlayerController::execClient_ReturnToOwnLobby },
		{ "Client_SystemMessage", &AGlobalPlayerController::execClient_SystemMessage },
		{ "Client_TravelToAddress", &AGlobalPlayerController::execClient_TravelToAddress },
		{ "Client_ZombieKillMessage", &AGlobalPlayerController::execClient_ZombieKillMessage },
		{ "HandleRejoinFindComplete", &AGlobalPlayerController::execHandleRejoinFindComplete },
		{ "Server_RequestKickPlayer", &AGlobalPlayerController::execServer_RequestKickPlayer },
		{ "Server_RequestLeaveMatchWait", &AGlobalPlayerController::execServer_RequestLeaveMatchWait },
		{ "Server_RequestReturnToLobby", &AGlobalPlayerController::execServer_RequestReturnToLobby },
		{ "Server_RequestStartMatch", &AGlobalPlayerController::execServer_RequestStartMatch },
		{ "Server_RequestTransferLeader", &AGlobalPlayerController::execServer_RequestTransferLeader },
		{ "Server_SetPlayerName", &AGlobalPlayerController::execServer_SetPlayerName },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_AGlobalPlayerController;
UClass* AGlobalPlayerController::GetPrivateStaticClass()
{
	using TClass = AGlobalPlayerController;
	if (!Z_Registration_Info_UClass_AGlobalPlayerController.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("GlobalPlayerController"),
			Z_Registration_Info_UClass_AGlobalPlayerController.InnerSingleton,
			StaticRegisterNativesAGlobalPlayerController,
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
	return Z_Registration_Info_UClass_AGlobalPlayerController.InnerSingleton;
}
UClass* Z_Construct_UClass_AGlobalPlayerController_NoRegister()
{
	return AGlobalPlayerController::GetPrivateStaticClass();
}
struct Z_Construct_UClass_AGlobalPlayerController_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "HideCategories", "Collision Rendering Transformation" },
		{ "IncludePath", "PlayerController/GlobalPlayerController.h" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_ActiveSearchingWidget_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_AutoReturnToLobbyTime_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathCamDuration_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathCamRise_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DeathScreenClass_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_FollowTarget_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_IMC_Character_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InitialHudClass_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PrimaryLayoutClass_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SearchingMatchWidgetClass_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpectateAnchorInterpSpeed_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpectateCamDistance_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpectateCamDistanceInterpSpeed_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpectateCamHeight_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpectateMouseSensitivity_MetaData[] = {
		{ "Category", "GlobalPlayerController" },
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SpectatorCam_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerController/GlobalPlayerController.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FObjectPropertyParams NewProp_ActiveSearchingWidget;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_AutoReturnToLobbyTime;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DeathCamDuration;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_DeathCamRise;
	static const UECodeGen_Private::FSoftClassPropertyParams NewProp_DeathScreenClass;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_FollowTarget;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_IMC_Character;
	static const UECodeGen_Private::FSoftClassPropertyParams NewProp_InitialHudClass;
	static const UECodeGen_Private::FClassPropertyParams NewProp_PrimaryLayoutClass;
	static const UECodeGen_Private::FSoftClassPropertyParams NewProp_SearchingMatchWidgetClass;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SpectateAnchorInterpSpeed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SpectateCamDistance;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SpectateCamDistanceInterpSpeed;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SpectateCamHeight;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_SpectateMouseSensitivity;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SpectatorCam;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_ArmLobbyWaitingRoom, "Client_ArmLobbyWaitingRoom" }, // 3118502973
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_EnterMatchWaiting, "Client_EnterMatchWaiting" }, // 1600209503
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_KillMessage, "Client_KillMessage" }, // 90922906
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingEnded, "Client_MatchmakingEnded" }, // 4270375984
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_MatchmakingStarted, "Client_MatchmakingStarted" }, // 3060328745
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_MatchResult, "Client_MatchResult" }, // 2902223592
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_PlaySoundAtLocation, "Client_PlaySoundAtLocation" }, // 2074934673
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_ReturnToOwnLobby, "Client_ReturnToOwnLobby" }, // 522214279
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_SystemMessage, "Client_SystemMessage" }, // 3206050217
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_TravelToAddress, "Client_TravelToAddress" }, // 3580463991
		{ &Z_Construct_UFunction_AGlobalPlayerController_Client_ZombieKillMessage, "Client_ZombieKillMessage" }, // 3554562788
		{ &Z_Construct_UFunction_AGlobalPlayerController_HandleRejoinFindComplete, "HandleRejoinFindComplete" }, // 668487148
		{ &Z_Construct_UFunction_AGlobalPlayerController_Server_RequestKickPlayer, "Server_RequestKickPlayer" }, // 112400088
		{ &Z_Construct_UFunction_AGlobalPlayerController_Server_RequestLeaveMatchWait, "Server_RequestLeaveMatchWait" }, // 3255837151
		{ &Z_Construct_UFunction_AGlobalPlayerController_Server_RequestReturnToLobby, "Server_RequestReturnToLobby" }, // 449126470
		{ &Z_Construct_UFunction_AGlobalPlayerController_Server_RequestStartMatch, "Server_RequestStartMatch" }, // 2918599288
		{ &Z_Construct_UFunction_AGlobalPlayerController_Server_RequestTransferLeader, "Server_RequestTransferLeader" }, // 413400213
		{ &Z_Construct_UFunction_AGlobalPlayerController_Server_SetPlayerName, "Server_SetPlayerName" }, // 2027191797
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AGlobalPlayerController>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_ActiveSearchingWidget = { "ActiveSearchingWidget", nullptr, (EPropertyFlags)0x0144000000080008, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, ActiveSearchingWidget), Z_Construct_UClass_UBaseCommonActivatableWidget_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_ActiveSearchingWidget_MetaData), NewProp_ActiveSearchingWidget_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_AutoReturnToLobbyTime = { "AutoReturnToLobbyTime", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, AutoReturnToLobbyTime), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_AutoReturnToLobbyTime_MetaData), NewProp_AutoReturnToLobbyTime_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_DeathCamDuration = { "DeathCamDuration", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, DeathCamDuration), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathCamDuration_MetaData), NewProp_DeathCamDuration_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_DeathCamRise = { "DeathCamRise", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, DeathCamRise), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathCamRise_MetaData), NewProp_DeathCamRise_MetaData) };
const UECodeGen_Private::FSoftClassPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_DeathScreenClass = { "DeathScreenClass", nullptr, (EPropertyFlags)0x0044000000010001, UECodeGen_Private::EPropertyGenFlags::SoftClass, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, DeathScreenClass), Z_Construct_UClass_UBaseCommonActivatableWidget_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DeathScreenClass_MetaData), NewProp_DeathScreenClass_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_FollowTarget = { "FollowTarget", nullptr, (EPropertyFlags)0x0144000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, FollowTarget), Z_Construct_UClass_APlayerCharacter_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_FollowTarget_MetaData), NewProp_FollowTarget_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_IMC_Character = { "IMC_Character", nullptr, (EPropertyFlags)0x0144000000010001, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, IMC_Character), Z_Construct_UClass_UInputMappingContext_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_IMC_Character_MetaData), NewProp_IMC_Character_MetaData) };
const UECodeGen_Private::FSoftClassPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_InitialHudClass = { "InitialHudClass", nullptr, (EPropertyFlags)0x0044000000010001, UECodeGen_Private::EPropertyGenFlags::SoftClass, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, InitialHudClass), Z_Construct_UClass_UBaseCommonActivatableWidget_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InitialHudClass_MetaData), NewProp_InitialHudClass_MetaData) };
const UECodeGen_Private::FClassPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_PrimaryLayoutClass = { "PrimaryLayoutClass", nullptr, (EPropertyFlags)0x0044000000010001, UECodeGen_Private::EPropertyGenFlags::Class, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, PrimaryLayoutClass), Z_Construct_UClass_UClass, Z_Construct_UClass_UGameCommonUserWidget_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PrimaryLayoutClass_MetaData), NewProp_PrimaryLayoutClass_MetaData) };
const UECodeGen_Private::FSoftClassPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SearchingMatchWidgetClass = { "SearchingMatchWidgetClass", nullptr, (EPropertyFlags)0x0044000000010001, UECodeGen_Private::EPropertyGenFlags::SoftClass, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SearchingMatchWidgetClass), Z_Construct_UClass_UBaseCommonActivatableWidget_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SearchingMatchWidgetClass_MetaData), NewProp_SearchingMatchWidgetClass_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateAnchorInterpSpeed = { "SpectateAnchorInterpSpeed", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SpectateAnchorInterpSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpectateAnchorInterpSpeed_MetaData), NewProp_SpectateAnchorInterpSpeed_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateCamDistance = { "SpectateCamDistance", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SpectateCamDistance), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpectateCamDistance_MetaData), NewProp_SpectateCamDistance_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateCamDistanceInterpSpeed = { "SpectateCamDistanceInterpSpeed", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SpectateCamDistanceInterpSpeed), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpectateCamDistanceInterpSpeed_MetaData), NewProp_SpectateCamDistanceInterpSpeed_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateCamHeight = { "SpectateCamHeight", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SpectateCamHeight), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpectateCamHeight_MetaData), NewProp_SpectateCamHeight_MetaData) };
const UECodeGen_Private::FFloatPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateMouseSensitivity = { "SpectateMouseSensitivity", nullptr, (EPropertyFlags)0x0040000000010001, UECodeGen_Private::EPropertyGenFlags::Float, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SpectateMouseSensitivity), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpectateMouseSensitivity_MetaData), NewProp_SpectateMouseSensitivity_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectatorCam = { "SpectatorCam", nullptr, (EPropertyFlags)0x0144000000000000, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerController, SpectatorCam), Z_Construct_UClass_ASpectatorCameraActor_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SpectatorCam_MetaData), NewProp_SpectatorCam_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_AGlobalPlayerController_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_ActiveSearchingWidget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_AutoReturnToLobbyTime,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_DeathCamDuration,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_DeathCamRise,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_DeathScreenClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_FollowTarget,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_IMC_Character,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_InitialHudClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_PrimaryLayoutClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SearchingMatchWidgetClass,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateAnchorInterpSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateCamDistance,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateCamDistanceInterpSpeed,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateCamHeight,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectateMouseSensitivity,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerController_Statics::NewProp_SpectatorCam,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerController_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_AGlobalPlayerController_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_APlayerController,
	(UObject* (*)())Z_Construct_UPackage__Script_PUBG,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerController_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_AGlobalPlayerController_Statics::ClassParams = {
	&AGlobalPlayerController::StaticClass,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_AGlobalPlayerController_Statics::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerController_Statics::PropPointers),
	0,
	0x009003A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerController_Statics::Class_MetaDataParams), Z_Construct_UClass_AGlobalPlayerController_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_AGlobalPlayerController()
{
	if (!Z_Registration_Info_UClass_AGlobalPlayerController.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AGlobalPlayerController.OuterSingleton, Z_Construct_UClass_AGlobalPlayerController_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AGlobalPlayerController.OuterSingleton;
}
AGlobalPlayerController::AGlobalPlayerController(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR(AGlobalPlayerController);
AGlobalPlayerController::~AGlobalPlayerController() {}
// ********** End Class AGlobalPlayerController ****************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h__Script_PUBG_Statics
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ EDeathSpectatePhase_StaticEnum, TEXT("EDeathSpectatePhase"), &Z_Registration_Info_UEnum_EDeathSpectatePhase, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 3484021724U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AGlobalPlayerController, AGlobalPlayerController::StaticClass, TEXT("AGlobalPlayerController"), &Z_Registration_Info_UClass_AGlobalPlayerController, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AGlobalPlayerController), 2121214442U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h__Script_PUBG_3833260084(TEXT("/Script/PUBG"),
	Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h__Script_PUBG_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h__Script_PUBG_Statics::ClassInfo),
	nullptr, 0,
	Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h__Script_PUBG_Statics::EnumInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerController_GlobalPlayerController_h__Script_PUBG_Statics::EnumInfo));
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
