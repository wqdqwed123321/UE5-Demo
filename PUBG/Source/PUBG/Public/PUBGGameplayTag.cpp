// Fill out your copyright notice in the Description page of Project Settings.

#include "PUBGGameplayTag.h"

namespace PUBGGameplayTag
{
	UE_DEFINE_GAMEPLAY_TAG(PUBG_UI_Stack_Hud, "PUBG.UI.WidgetStack.Hud");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_UI_Stack_Menu, "PUBG.UI.WidgetStack.Menu");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_UI_Stack_Modal, "PUBG.UI.WidgetStack.Modal");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_UI_Stack_Frontend, "PUBG.UI.WidgetStack.Frontend");

	UE_DEFINE_GAMEPLAY_TAG(PUBG_Ability_HealItem_Bandage, "PUBG.Ability.HealItem.Bandage");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_Ability_Movement_ClimbVault, "PUBG.Ability.Movement.ClimbVault");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_Ability_Combat_Punch, "PUBG.Ability.Combat.Punch");

	UE_DEFINE_GAMEPLAY_TAG(PUBG_Event_Punch_End, "PUBG.Event.Punch.End");

	UE_DEFINE_GAMEPLAY_TAG(PUBG_BackpackItemInstance_MagazineSize, "PUBG.BackpackItemInstance.MagazineSize");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_BackpackItemInstance_CurrentAmmo, "PUBG.BackpackItemInstance.CurrentAmmo");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_BackpackItemInstance_HelmetDurability, "PUBG.BackpackItemInstance.HelmetDurability");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_BackpackItemInstance_VestDurability, "PUBG.BackpackItemInstance.VestDurability");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_BackpackItemInstance_CurrentFireMode, "PUBG.BackpackItemInstance.CurrentFireMode");

	UE_DEFINE_GAMEPLAY_TAG(PUBG_GE_BackpackCapacity, "PUBG.GE.BackpackCapacity");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_GE_MaxBackpackCapacity, "PUBG.GE.MaxBackpackCapacity");
	UE_DEFINE_GAMEPLAY_TAG(PUBG_GE_Damage, "PUBG.GE.Damage");
}
