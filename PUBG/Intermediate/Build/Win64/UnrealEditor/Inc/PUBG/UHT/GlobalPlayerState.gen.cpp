// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "PlayerState/GlobalPlayerState.h"
#include "GenericTeamAgentInterface.h"
#include "PUBGType.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeGlobalPlayerState() {}

// ********** Begin Cross Module References ********************************************************
AIMODULE_API UClass* Z_Construct_UClass_UGenericTeamAgentInterface_NoRegister();
AIMODULE_API UScriptStruct* Z_Construct_UScriptStruct_FGenericTeamId();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FGuid();
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FVector();
ENGINE_API UClass* Z_Construct_UClass_APlayerState();
GAMEPLAYABILITIES_API UClass* Z_Construct_UClass_UAbilitySystemInterface_NoRegister();
PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerState();
PUBG_API UClass* Z_Construct_UClass_AGlobalPlayerState_NoRegister();
PUBG_API UClass* Z_Construct_UClass_UBackpackManagerComponent_NoRegister();
PUBG_API UClass* Z_Construct_UClass_UCharacterAbilitySystemComponent_NoRegister();
PUBG_API UClass* Z_Construct_UClass_UCharacterAttributeSet_NoRegister();
PUBG_API UEnum* Z_Construct_UEnum_PUBG_EKillFeedType();
PUBG_API UFunction* Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature();
PUBG_API UScriptStruct* Z_Construct_UScriptStruct_FMapMarkerInfo();
UPackage* Z_Construct_UPackage__Script_PUBG();
// ********** End Cross Module References **********************************************************

// ********** Begin Delegate FOnPlayerReadyChanged *************************************************
struct Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics
{
	struct _Script_PUBG_eventOnPlayerReadyChanged_Parms
	{
		bool bReady;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bReady_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bReady;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};
void Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::NewProp_bReady_SetBit(void* Obj)
{
	((_Script_PUBG_eventOnPlayerReadyChanged_Parms*)Obj)->bReady = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::NewProp_bReady = { "bReady", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(_Script_PUBG_eventOnPlayerReadyChanged_Parms), &Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::NewProp_bReady_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::NewProp_bReady,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::PropPointers) < 2048);
const UECodeGen_Private::FDelegateFunctionParams Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UPackage__Script_PUBG, nullptr, "OnPlayerReadyChanged__DelegateSignature", Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::PropPointers), sizeof(Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::_Script_PUBG_eventOnPlayerReadyChanged_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::Function_MetaDataParams), Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::_Script_PUBG_eventOnPlayerReadyChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature_Statics::FuncParams);
	}
	return ReturnFunction;
}
void FOnPlayerReadyChanged_DelegateWrapper(const FMulticastScriptDelegate& OnPlayerReadyChanged, bool bReady)
{
	struct _Script_PUBG_eventOnPlayerReadyChanged_Parms
	{
		bool bReady;
	};
	_Script_PUBG_eventOnPlayerReadyChanged_Parms Parms;
	Parms.bReady=bReady ? true : false;
	OnPlayerReadyChanged.ProcessMulticastDelegate<UObject>(&Parms);
}
// ********** End Delegate FOnPlayerReadyChanged ***************************************************

// ********** Begin Class AGlobalPlayerState Function Multicast_ChatMessage ************************
struct GlobalPlayerState_eventMulticast_ChatMessage_Parms
{
	FString SenderName;
	FString Message;
};
static FName NAME_AGlobalPlayerState_Multicast_ChatMessage = FName(TEXT("Multicast_ChatMessage"));
void AGlobalPlayerState::Multicast_ChatMessage(const FString& SenderName, const FString& Message)
{
	GlobalPlayerState_eventMulticast_ChatMessage_Parms Parms;
	Parms.SenderName=SenderName;
	Parms.Message=Message;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_Multicast_ChatMessage);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SenderName_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Message_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_SenderName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Message;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::NewProp_SenderName = { "SenderName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventMulticast_ChatMessage_Parms, SenderName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SenderName_MetaData), NewProp_SenderName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::NewProp_Message = { "Message", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventMulticast_ChatMessage_Parms, Message), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Message_MetaData), NewProp_Message_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::NewProp_SenderName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::NewProp_Message,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "Multicast_ChatMessage", Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::PropPointers), sizeof(GlobalPlayerState_eventMulticast_ChatMessage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00024CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventMulticast_ChatMessage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execMulticast_ChatMessage)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_SenderName);
	P_GET_PROPERTY(FStrProperty,Z_Param_Message);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Multicast_ChatMessage_Implementation(Z_Param_SenderName,Z_Param_Message);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function Multicast_ChatMessage **************************

// ********** Begin Class AGlobalPlayerState Function Multicast_KillFeed ***************************
struct GlobalPlayerState_eventMulticast_KillFeed_Parms
{
	FString KillerName;
	FString VictimName;
	EKillFeedType FeedType;
	bool bZoneDeath;
};
static FName NAME_AGlobalPlayerState_Multicast_KillFeed = FName(TEXT("Multicast_KillFeed"));
void AGlobalPlayerState::Multicast_KillFeed(const FString& KillerName, const FString& VictimName, EKillFeedType FeedType, bool bZoneDeath)
{
	GlobalPlayerState_eventMulticast_KillFeed_Parms Parms;
	Parms.KillerName=KillerName;
	Parms.VictimName=VictimName;
	Parms.FeedType=FeedType;
	Parms.bZoneDeath=bZoneDeath ? true : false;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_Multicast_KillFeed);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_KillerName_MetaData[] = {
		{ "NativeConst", "" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_VictimName_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_KillerName;
	static const UECodeGen_Private::FStrPropertyParams NewProp_VictimName;
	static const UECodeGen_Private::FBytePropertyParams NewProp_FeedType_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_FeedType;
	static void NewProp_bZoneDeath_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bZoneDeath;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_KillerName = { "KillerName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventMulticast_KillFeed_Parms, KillerName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_KillerName_MetaData), NewProp_KillerName_MetaData) };
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_VictimName = { "VictimName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventMulticast_KillFeed_Parms, VictimName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_VictimName_MetaData), NewProp_VictimName_MetaData) };
const UECodeGen_Private::FBytePropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_FeedType_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_FeedType = { "FeedType", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Enum, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventMulticast_KillFeed_Parms, FeedType), Z_Construct_UEnum_PUBG_EKillFeedType, METADATA_PARAMS(0, nullptr) }; // 234721871
void Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_bZoneDeath_SetBit(void* Obj)
{
	((GlobalPlayerState_eventMulticast_KillFeed_Parms*)Obj)->bZoneDeath = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_bZoneDeath = { "bZoneDeath", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerState_eventMulticast_KillFeed_Parms), &Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_bZoneDeath_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_KillerName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_VictimName,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_FeedType_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_FeedType,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::NewProp_bZoneDeath,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "Multicast_KillFeed", Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::PropPointers), sizeof(GlobalPlayerState_eventMulticast_KillFeed_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00024C40, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventMulticast_KillFeed_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execMulticast_KillFeed)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_KillerName);
	P_GET_PROPERTY(FStrProperty,Z_Param_VictimName);
	P_GET_ENUM(EKillFeedType,Z_Param_FeedType);
	P_GET_UBOOL(Z_Param_bZoneDeath);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Multicast_KillFeed_Implementation(Z_Param_KillerName,Z_Param_VictimName,EKillFeedType(Z_Param_FeedType),Z_Param_bZoneDeath);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function Multicast_KillFeed *****************************

// ********** Begin Class AGlobalPlayerState Function Multicast_SystemMessage **********************
struct GlobalPlayerState_eventMulticast_SystemMessage_Parms
{
	FString Message;
};
static FName NAME_AGlobalPlayerState_Multicast_SystemMessage = FName(TEXT("Multicast_SystemMessage"));
void AGlobalPlayerState::Multicast_SystemMessage(const FString& Message)
{
	GlobalPlayerState_eventMulticast_SystemMessage_Parms Parms;
	Parms.Message=Message;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_Multicast_SystemMessage);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Message_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_Message;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::NewProp_Message = { "Message", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventMulticast_SystemMessage_Parms, Message), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Message_MetaData), NewProp_Message_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::NewProp_Message,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "Multicast_SystemMessage", Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::PropPointers), sizeof(GlobalPlayerState_eventMulticast_SystemMessage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00024CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventMulticast_SystemMessage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execMulticast_SystemMessage)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_Message);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Multicast_SystemMessage_Implementation(Z_Param_Message);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function Multicast_SystemMessage ************************

// ********** Begin Class AGlobalPlayerState Function OnRep_bReady *********************************
struct Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "OnRep_bReady", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execOnRep_bReady)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnRep_bReady();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function OnRep_bReady ***********************************

// ********** Begin Class AGlobalPlayerState Function OnRep_PartyID ********************************
struct Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "OnRep_PartyID", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00080401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execOnRep_PartyID)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->OnRep_PartyID();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function OnRep_PartyID **********************************

// ********** Begin Class AGlobalPlayerState Function Server_ClearMapMarker ************************
static FName NAME_AGlobalPlayerState_Server_ClearMapMarker = FName(TEXT("Server_ClearMapMarker"));
void AGlobalPlayerState::Server_ClearMapMarker()
{
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_Server_ClearMapMarker);
	ProcessEvent(Func,NULL);
}
struct Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "Server_ClearMapMarker", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker_Statics::Function_MetaDataParams)},  };
UFunction* Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execServer_ClearMapMarker)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_ClearMapMarker_Implementation();
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function Server_ClearMapMarker **************************

// ********** Begin Class AGlobalPlayerState Function Server_SendChatMessage ***********************
struct GlobalPlayerState_eventServer_SendChatMessage_Parms
{
	FString Message;
};
static FName NAME_AGlobalPlayerState_Server_SendChatMessage = FName(TEXT("Server_SendChatMessage"));
void AGlobalPlayerState::Server_SendChatMessage(const FString& Message)
{
	GlobalPlayerState_eventServer_SendChatMessage_Parms Parms;
	Parms.Message=Message;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_Server_SendChatMessage);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Message_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStrPropertyParams NewProp_Message;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStrPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::NewProp_Message = { "Message", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventServer_SendChatMessage_Parms, Message), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Message_MetaData), NewProp_Message_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::NewProp_Message,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "Server_SendChatMessage", Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::PropPointers), sizeof(GlobalPlayerState_eventServer_SendChatMessage_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventServer_SendChatMessage_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execServer_SendChatMessage)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_Message);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_SendChatMessage_Implementation(Z_Param_Message);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function Server_SendChatMessage *************************

// ********** Begin Class AGlobalPlayerState Function Server_SetMapMarker **************************
struct GlobalPlayerState_eventServer_SetMapMarker_Parms
{
	FVector InLocation;
};
static FName NAME_AGlobalPlayerState_Server_SetMapMarker = FName(TEXT("Server_SetMapMarker"));
void AGlobalPlayerState::Server_SetMapMarker(FVector const& InLocation)
{
	GlobalPlayerState_eventServer_SetMapMarker_Parms Parms;
	Parms.InLocation=InLocation;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_Server_SetMapMarker);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InLocation_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_InLocation;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::NewProp_InLocation = { "InLocation", nullptr, (EPropertyFlags)0x0010000008000082, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventServer_SetMapMarker_Parms, InLocation), Z_Construct_UScriptStruct_FVector, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InLocation_MetaData), NewProp_InLocation_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::NewProp_InLocation,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "Server_SetMapMarker", Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::PropPointers), sizeof(GlobalPlayerState_eventServer_SetMapMarker_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00A20CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventServer_SetMapMarker_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execServer_SetMapMarker)
{
	P_GET_STRUCT(FVector,Z_Param_InLocation);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Server_SetMapMarker_Implementation(Z_Param_InLocation);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function Server_SetMapMarker ****************************

// ********** Begin Class AGlobalPlayerState Function ServerSetPartyID *****************************
struct GlobalPlayerState_eventServerSetPartyID_Parms
{
	FGuid InPartyID;
};
static FName NAME_AGlobalPlayerState_ServerSetPartyID = FName(TEXT("ServerSetPartyID"));
void AGlobalPlayerState::ServerSetPartyID(FGuid const& InPartyID)
{
	GlobalPlayerState_eventServerSetPartyID_Parms Parms;
	Parms.InPartyID=InPartyID;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_ServerSetPartyID);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_InPartyID_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FStructPropertyParams NewProp_InPartyID;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FStructPropertyParams Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::NewProp_InPartyID = { "InPartyID", nullptr, (EPropertyFlags)0x0010000008000082, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(GlobalPlayerState_eventServerSetPartyID_Parms, InPartyID), Z_Construct_UScriptStruct_FGuid, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_InPartyID_MetaData), NewProp_InPartyID_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::NewProp_InPartyID,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "ServerSetPartyID", Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::PropPointers), sizeof(GlobalPlayerState_eventServerSetPartyID_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00A20CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventServerSetPartyID_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execServerSetPartyID)
{
	P_GET_STRUCT(FGuid,Z_Param_InPartyID);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ServerSetPartyID_Implementation(Z_Param_InPartyID);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function ServerSetPartyID *******************************

// ********** Begin Class AGlobalPlayerState Function ServerSetReady *******************************
struct GlobalPlayerState_eventServerSetReady_Parms
{
	bool bNewReady;
};
static FName NAME_AGlobalPlayerState_ServerSetReady = FName(TEXT("ServerSetReady"));
void AGlobalPlayerState::ServerSetReady(bool bNewReady)
{
	GlobalPlayerState_eventServerSetReady_Parms Parms;
	Parms.bNewReady=bNewReady ? true : false;
	UFunction* Func = FindFunctionChecked(NAME_AGlobalPlayerState_ServerSetReady);
	ProcessEvent(Func,&Parms);
}
struct Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Function_MetaDataParams[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
#endif // WITH_METADATA
	static void NewProp_bNewReady_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bNewReady;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
void Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::NewProp_bNewReady_SetBit(void* Obj)
{
	((GlobalPlayerState_eventServerSetReady_Parms*)Obj)->bNewReady = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::NewProp_bNewReady = { "bNewReady", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(GlobalPlayerState_eventServerSetReady_Parms), &Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::NewProp_bNewReady_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::NewProp_bNewReady,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::PropPointers) < 2048);
const UECodeGen_Private::FFunctionParams Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::FuncParams = { { (UObject*(*)())Z_Construct_UClass_AGlobalPlayerState, nullptr, "ServerSetReady", Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::PropPointers, UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::PropPointers), sizeof(GlobalPlayerState_eventServerSetReady_Parms), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::Function_MetaDataParams), Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::Function_MetaDataParams)},  };
static_assert(sizeof(GlobalPlayerState_eventServerSetReady_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady()
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady_Statics::FuncParams);
	}
	return ReturnFunction;
}
DEFINE_FUNCTION(AGlobalPlayerState::execServerSetReady)
{
	P_GET_UBOOL(Z_Param_bNewReady);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->ServerSetReady_Implementation(Z_Param_bNewReady);
	P_NATIVE_END;
}
// ********** End Class AGlobalPlayerState Function ServerSetReady *********************************

// ********** Begin Class AGlobalPlayerState *******************************************************
void AGlobalPlayerState::StaticRegisterNativesAGlobalPlayerState()
{
	UClass* Class = AGlobalPlayerState::StaticClass();
	static const FNameNativePtrPair Funcs[] = {
		{ "Multicast_ChatMessage", &AGlobalPlayerState::execMulticast_ChatMessage },
		{ "Multicast_KillFeed", &AGlobalPlayerState::execMulticast_KillFeed },
		{ "Multicast_SystemMessage", &AGlobalPlayerState::execMulticast_SystemMessage },
		{ "OnRep_bReady", &AGlobalPlayerState::execOnRep_bReady },
		{ "OnRep_PartyID", &AGlobalPlayerState::execOnRep_PartyID },
		{ "Server_ClearMapMarker", &AGlobalPlayerState::execServer_ClearMapMarker },
		{ "Server_SendChatMessage", &AGlobalPlayerState::execServer_SendChatMessage },
		{ "Server_SetMapMarker", &AGlobalPlayerState::execServer_SetMapMarker },
		{ "ServerSetPartyID", &AGlobalPlayerState::execServerSetPartyID },
		{ "ServerSetReady", &AGlobalPlayerState::execServerSetReady },
	};
	FNativeFunctionRegistrar::RegisterFunctions(Class, Funcs, UE_ARRAY_COUNT(Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_AGlobalPlayerState;
UClass* AGlobalPlayerState::GetPrivateStaticClass()
{
	using TClass = AGlobalPlayerState;
	if (!Z_Registration_Info_UClass_AGlobalPlayerState.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("GlobalPlayerState"),
			Z_Registration_Info_UClass_AGlobalPlayerState.InnerSingleton,
			StaticRegisterNativesAGlobalPlayerState,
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
	return Z_Registration_Info_UClass_AGlobalPlayerState.InnerSingleton;
}
UClass* Z_Construct_UClass_AGlobalPlayerState_NoRegister()
{
	return AGlobalPlayerState::GetPrivateStaticClass();
}
struct Z_Construct_UClass_AGlobalPlayerState_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "HideCategories", "Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "PlayerState/GlobalPlayerState.h" },
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnReadyChanged_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BackpackManagerComponent_MetaData[] = {
		{ "Category", "GlobalPlayerState" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CharacterAbilitySystemComponent_MetaData[] = {
		{ "Category", "GlobalPlayerState" },
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CharacterAttributeSet_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_MapMarker_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_PartyID_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TeamId_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bIsPartyLeader_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_bReady_MetaData[] = {
		{ "ModuleRelativePath", "Public/PlayerState/GlobalPlayerState.h" },
	};
#endif // WITH_METADATA
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnReadyChanged;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_BackpackManagerComponent;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CharacterAbilitySystemComponent;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_CharacterAttributeSet;
	static const UECodeGen_Private::FStructPropertyParams NewProp_MapMarker;
	static const UECodeGen_Private::FStructPropertyParams NewProp_PartyID;
	static const UECodeGen_Private::FStructPropertyParams NewProp_TeamId;
	static void NewProp_bIsPartyLeader_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bIsPartyLeader;
	static void NewProp_bReady_SetBit(void* Obj);
	static const UECodeGen_Private::FBoolPropertyParams NewProp_bReady;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
	static UObject* (*const DependentSingletons[])();
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_AGlobalPlayerState_Multicast_ChatMessage, "Multicast_ChatMessage" }, // 4242145243
		{ &Z_Construct_UFunction_AGlobalPlayerState_Multicast_KillFeed, "Multicast_KillFeed" }, // 4150397693
		{ &Z_Construct_UFunction_AGlobalPlayerState_Multicast_SystemMessage, "Multicast_SystemMessage" }, // 1091467272
		{ &Z_Construct_UFunction_AGlobalPlayerState_OnRep_bReady, "OnRep_bReady" }, // 2831313105
		{ &Z_Construct_UFunction_AGlobalPlayerState_OnRep_PartyID, "OnRep_PartyID" }, // 499009067
		{ &Z_Construct_UFunction_AGlobalPlayerState_Server_ClearMapMarker, "Server_ClearMapMarker" }, // 3537048444
		{ &Z_Construct_UFunction_AGlobalPlayerState_Server_SendChatMessage, "Server_SendChatMessage" }, // 1607851546
		{ &Z_Construct_UFunction_AGlobalPlayerState_Server_SetMapMarker, "Server_SetMapMarker" }, // 1406403880
		{ &Z_Construct_UFunction_AGlobalPlayerState_ServerSetPartyID, "ServerSetPartyID" }, // 2880416776
		{ &Z_Construct_UFunction_AGlobalPlayerState_ServerSetReady, "ServerSetReady" }, // 259283695
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static const UECodeGen_Private::FImplementedInterfaceParams InterfaceParams[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AGlobalPlayerState>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
const UECodeGen_Private::FMulticastDelegatePropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_OnReadyChanged = { "OnReadyChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, OnReadyChanged), Z_Construct_UDelegateFunction_PUBG_OnPlayerReadyChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnReadyChanged_MetaData), NewProp_OnReadyChanged_MetaData) }; // 4246256558
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_BackpackManagerComponent = { "BackpackManagerComponent", nullptr, (EPropertyFlags)0x01440000000b0009, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, BackpackManagerComponent), Z_Construct_UClass_UBackpackManagerComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BackpackManagerComponent_MetaData), NewProp_BackpackManagerComponent_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_CharacterAbilitySystemComponent = { "CharacterAbilitySystemComponent", nullptr, (EPropertyFlags)0x01440000000b0009, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, CharacterAbilitySystemComponent), Z_Construct_UClass_UCharacterAbilitySystemComponent_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CharacterAbilitySystemComponent_MetaData), NewProp_CharacterAbilitySystemComponent_MetaData) };
const UECodeGen_Private::FObjectPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_CharacterAttributeSet = { "CharacterAttributeSet", nullptr, (EPropertyFlags)0x0144000000080008, UECodeGen_Private::EPropertyGenFlags::Object | UECodeGen_Private::EPropertyGenFlags::ObjectPtr, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, CharacterAttributeSet), Z_Construct_UClass_UCharacterAttributeSet_NoRegister, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CharacterAttributeSet_MetaData), NewProp_CharacterAttributeSet_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_MapMarker = { "MapMarker", nullptr, (EPropertyFlags)0x0040000000000020, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, MapMarker), Z_Construct_UScriptStruct_FMapMarkerInfo, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_MapMarker_MetaData), NewProp_MapMarker_MetaData) }; // 462695851
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_PartyID = { "PartyID", "OnRep_PartyID", (EPropertyFlags)0x0040000100000020, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, PartyID), Z_Construct_UScriptStruct_FGuid, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_PartyID_MetaData), NewProp_PartyID_MetaData) };
const UECodeGen_Private::FStructPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_TeamId = { "TeamId", nullptr, (EPropertyFlags)0x0040000000000020, UECodeGen_Private::EPropertyGenFlags::Struct, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, STRUCT_OFFSET(AGlobalPlayerState, TeamId), Z_Construct_UScriptStruct_FGenericTeamId, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TeamId_MetaData), NewProp_TeamId_MetaData) }; // 2198226523
void Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bIsPartyLeader_SetBit(void* Obj)
{
	((AGlobalPlayerState*)Obj)->bIsPartyLeader = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bIsPartyLeader = { "bIsPartyLeader", nullptr, (EPropertyFlags)0x0040000000000020, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(AGlobalPlayerState), &Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bIsPartyLeader_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bIsPartyLeader_MetaData), NewProp_bIsPartyLeader_MetaData) };
void Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bReady_SetBit(void* Obj)
{
	((AGlobalPlayerState*)Obj)->bReady = 1;
}
const UECodeGen_Private::FBoolPropertyParams Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bReady = { "bReady", "OnRep_bReady", (EPropertyFlags)0x0040000100000020, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, RF_Public|RF_Transient|RF_MarkAsNative, nullptr, nullptr, 1, sizeof(bool), sizeof(AGlobalPlayerState), &Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bReady_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_bReady_MetaData), NewProp_bReady_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const Z_Construct_UClass_AGlobalPlayerState_Statics::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_OnReadyChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_BackpackManagerComponent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_CharacterAbilitySystemComponent,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_CharacterAttributeSet,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_MapMarker,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_PartyID,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_TeamId,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bIsPartyLeader,
	(const UECodeGen_Private::FPropertyParamsBase*)&Z_Construct_UClass_AGlobalPlayerState_Statics::NewProp_bReady,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerState_Statics::PropPointers) < 2048);
UObject* (*const Z_Construct_UClass_AGlobalPlayerState_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_APlayerState,
	(UObject* (*)())Z_Construct_UPackage__Script_PUBG,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerState_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FImplementedInterfaceParams Z_Construct_UClass_AGlobalPlayerState_Statics::InterfaceParams[] = {
	{ Z_Construct_UClass_UAbilitySystemInterface_NoRegister, (int32)VTABLE_OFFSET(AGlobalPlayerState, IAbilitySystemInterface), false },  // 1199015870
	{ Z_Construct_UClass_UGenericTeamAgentInterface_NoRegister, (int32)VTABLE_OFFSET(AGlobalPlayerState, IGenericTeamAgentInterface), false },  // 657866642
};
const UECodeGen_Private::FClassParams Z_Construct_UClass_AGlobalPlayerState_Statics::ClassParams = {
	&AGlobalPlayerState::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	Z_Construct_UClass_AGlobalPlayerState_Statics::PropPointers,
	InterfaceParams,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerState_Statics::PropPointers),
	UE_ARRAY_COUNT(InterfaceParams),
	0x009003A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_AGlobalPlayerState_Statics::Class_MetaDataParams), Z_Construct_UClass_AGlobalPlayerState_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_AGlobalPlayerState()
{
	if (!Z_Registration_Info_UClass_AGlobalPlayerState.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AGlobalPlayerState.OuterSingleton, Z_Construct_UClass_AGlobalPlayerState_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_AGlobalPlayerState.OuterSingleton;
}
#if VALIDATE_CLASS_REPS
void AGlobalPlayerState::ValidateGeneratedRepEnums(const TArray<struct FRepRecord>& ClassReps) const
{
	static FName Name_MapMarker(TEXT("MapMarker"));
	static FName Name_PartyID(TEXT("PartyID"));
	static FName Name_TeamId(TEXT("TeamId"));
	static FName Name_bIsPartyLeader(TEXT("bIsPartyLeader"));
	static FName Name_bReady(TEXT("bReady"));
	const bool bIsValid = true
		&& Name_MapMarker == ClassReps[(int32)ENetFields_Private::MapMarker].Property->GetFName()
		&& Name_PartyID == ClassReps[(int32)ENetFields_Private::PartyID].Property->GetFName()
		&& Name_TeamId == ClassReps[(int32)ENetFields_Private::TeamId].Property->GetFName()
		&& Name_bIsPartyLeader == ClassReps[(int32)ENetFields_Private::bIsPartyLeader].Property->GetFName()
		&& Name_bReady == ClassReps[(int32)ENetFields_Private::bReady].Property->GetFName();
	checkf(bIsValid, TEXT("UHT Generated Rep Indices do not match runtime populated Rep Indices for properties in AGlobalPlayerState"));
}
#endif
DEFINE_VTABLE_PTR_HELPER_CTOR(AGlobalPlayerState);
AGlobalPlayerState::~AGlobalPlayerState() {}
// ********** End Class AGlobalPlayerState *********************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h__Script_PUBG_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AGlobalPlayerState, AGlobalPlayerState::StaticClass, TEXT("AGlobalPlayerState"), &Z_Registration_Info_UClass_AGlobalPlayerState, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AGlobalPlayerState), 249562222U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h__Script_PUBG_1404016033(TEXT("/Script/PUBG"),
	Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h__Script_PUBG_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_PUBG_Source_PUBG_Public_PlayerState_GlobalPlayerState_h__Script_PUBG_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
