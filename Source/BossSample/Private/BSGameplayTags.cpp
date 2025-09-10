// Fill out your copyright notice in the Description page of Project Settings.


#include "BSGameplayTags.h"

#include "GameplayTagsManager.h"

namespace BSGameplayTags
{
	/***************
		 * Stats
		 ***************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_Health, "Stat.Health", "Current health");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_MaxHealth, "Stat.MaxHealth", "Max health");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_Stamina, "Stat.Stamina", "Current stamina");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_MaxStamina, "Stat.MaxStamina", "Max stamina");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_AttackPower, "Stat.AttackPower", "Attack power");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_Defense, "Stat.Defense", "Defense");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_CritChance, "Stat.CritChance", "Critical hit chance [0..1]");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stat_CritMult, "Stat.CritMult", "Critical multiplier [<= 1]");

	/****************
	 * Status
	 ****************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_DamageImmunity, "Status.DamageImmunity", "Immune to damage");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_DebuffImmunity, "Status.DebuffImmunity", "Immune to debuff");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Invincible, "Status.Invincible", "Invincible state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_PerfectBlock, "Status.PerfectBlock", "Perfect block state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Blocking, "Status.Blocking", "Currently blocking");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_MovementBlocked, "Status.MovementBlocked", "Movement input is blocked");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_HpRegenActive, "Status.HpRegenActive", "Health regeneration active");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_StaminaRegenActive, "Status.StaminaRegenActive", "Stamina regeneration active");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_UnavailableAbility, "Status.UnavailableAbility", "Cannot use abilities");

	/****************
	 * State
	 ****************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Action, "State.Action", "Action state group");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Movement, "State.Movement", "Movement state group");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Control, "State.Control", "Control state group");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Vital, "State.Vital", "Vital state group");

	// State.Action.*
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Action_Idle, "State.Action.Idle", "Idle action");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Action_Attack, "State.Action.Attack", "Attacking");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Action_Block, "State.Action.Block", "Blocking");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Action_Dodge, "State.Action.Dodge", "Dodging");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Action_Hit, "State.Action.Hit", "Hit reaction");

	// State.Movement.*
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Movement_Grounded, "State.Movement.Grounded", "On ground");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Movement_Airborne, "State.Movement.Airborne", "Airborne");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Movement_Move, "State.Movement.Move", "Moving");

	// State.Control.*
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Control_Normal, "State.Control.Normal", "Controllable");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Control_Stun, "State.Control.Stun", "Stunned");

	// State.Vital.*
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Vital_Alive, "State.Vital.Alive", "Alive");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(State_Vital_Dead, "State.Vital.Dead", "Dead");

	/***************
	 * Ability
	 ***************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Attack, "Ability.Attack", "Attack ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Block, "Ability.Block", "Block ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Dodge, "Ability.Dodge", "Dodge ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Skill, "Ability.Skill", "Skill ability");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type, "Ability.Type", "Ability type root");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Projectile, "Ability.Type.Projectile", "Projectile ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_AOE, "Ability.Type.AOE", "Area ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_DOT, "Ability.Type.DOT", "Damage over time");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Channeled, "Ability.Type.Channeled", "Channeled ability");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Melee, "Ability.Type.Melee", "Melee");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Ranged, "Ability.Type.Ranged", "Ranged");

	/**************
	 * Targeting
	 **************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Targeting_LineTrace, "Targeting.LineTrace", "Line trace targeting");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Targeting_Cone, "Targeting.Cone", "Cone targeting");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Targeting_Sphere, "Targeting.Sphere", "Sphere/Overlaps targeting");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Targeting_GroundTarget, "Targeting.GroundTarget", "Ground reticle targeting");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Targeting_Projectile, "Targeting.Projectile", "Projectile-based targeting");

	/**************
	 * Damage
	 **************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type, "Damage.Type", "Damage type root");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_Physical, "Damage.Type.Physical", "Physical");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_Fire, "Damage.Type.Fire", "Fire");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_Ice, "Damage.Type.Ice", "Ice");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_Lightning, "Damage.Type.Lightning", "Lightning");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_Poison, "Damage.Type.Poison", "Poison");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_Arcane, "Damage.Type.Arcane", "Arcane");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Type_True, "Damage.Type.True", "True damage (ignore armor)");

	/**************
	 * SetByCaller
	 **************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Damage, "SetByCaller.Damage", "Base damage (runtime)");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_APScale, "SetByCaller.APScale", "AttackPower scale");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_BonusFlat, "SetByCaller.BonusFlat", "Flat bonus");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_FinalMult, "SetByCaller.FinalMult", "Final multiplier");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Cooldown, "SetByCaller.Cooldown", "Cooldown");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(SetByCaller_Stamina, "SetByCaller.Stamina", "Cost Stamina");

	/**************
	 * Events
	 **************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Death, "Event.Death", "Death event");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_Attack, "Event.Montage.Attack", "Montage attack event");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_Block, "Event.Montage.Block", "Montage block event");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Montage_Dodge, "Event.Montage.Dodge", "Montage dodge event");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Input_Attack, "Event.Input.Attack", "Input: Attack");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Input_Block, "Event.Input.Block", "Input: Block");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Input_Dodge, "Event.Input.Dodge", "Input: Dodge");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Hit, "Event.Hit", "Generic hit event");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_ProjectileHit, "Event.ProjectileHit", "Projectile collision event");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_DamageApplied, "Event.DamageApplied", "Damage applied event");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Attack_ComboOpen, "Event.Attack.ComboOpen", "Attack combo opened");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Event_Attack_ComboClose, "Event.Attack.ComboClose", "Attack combo closed");

	/************
	 * GameplayCues
	 ************/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_Hit, "GameplayCue.Hit", "Generic hit cue");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_Hit_Crit, "GameplayCue.Hit.Crit", "Critical hit cue");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_AOE_Start, "GameplayCue.AOE.Start", "AOE start cue");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_AOE_Loop, "GameplayCue.AOE.Loop", "AOE loop cue");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_AOE_End, "GameplayCue.AOE.End", "AOE end cue");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(GameplayCue_Death, "GameplayCue.Death", "Death cue");

	/************
	* Cooldown Skill
	************/

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cooldown_Skill, "Cooldown.Skill", "Skill cooldown tag");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cooldown_Dodge, "Cooldown.Dodge", "Dodge cooldown tag");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cooldown_Block, "Cooldown.Block", "Block cooldown tag");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cooldown_Attack, "Cooldown.Attack", "Attack cooldown tag");

	/************
	* Data
	************/

}
