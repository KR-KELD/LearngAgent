// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"


namespace BSGameplayTags
{
	/***************
	 * Stats (속성)
	 ***************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_Health);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_MaxHealth);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_Stamina);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_MaxStamina);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_AttackPower);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_Defense);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_CritChance);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stat_CritMult);

	/****************
	 * Status (버프/면역/상태)
	 ****************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_DamageImmunity);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_DebuffImmunity);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Invincible);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_PerfectBlock);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Blocking);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_MovementBlocked);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_HpRegenActive);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_StaminaRegenActive);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_UnavailableAbility);

	/****************
	 * State (단일 상태 그룹)
	 ****************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Action);    // 그룹 루트
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement);  // 그룹 루트
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Control);   // 그룹 루트
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Vital);     // 그룹 루트

	// State.Action.*
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Action_Idle);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Action_Attack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Action_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Action_Dodge);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Action_Hit);

	// State.Movement.*
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement_Grounded);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement_Airborne);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Movement_Move);

	// State.Control.*
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Control_Normal);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Control_Stun);

	// State.Vital.*
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Vital_Alive);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(State_Vital_Dead);

	/***************
	 * Ability (능력)
	 ***************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Attack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Dodge);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Skill);

	// Ability 타입 체계 (스킬/공통 모두 사용)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type);             // 루트
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type_Projectile);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type_AOE);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type_DOT);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type_Channeled);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type_Melee);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Type_Ranged);

	// [Deprecated] 기존 이름 유지
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Ability_Skill_Type);

	/**************
	 * Targeting (타겟 획득/판정 방식)
	 **************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Targeting_LineTrace);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Targeting_Cone);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Targeting_Sphere);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Targeting_GroundTarget);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Targeting_Projectile);

	/**************
	 * Damage (타입/플래그)
	 **************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type); // 루트
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Physical);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Fire);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Ice);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Lightning);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Poison);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Arcane);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_True); // 방어 무시

	/**************
	 * SetByCaller (런타임 파라미터)
	 **************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Damage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_APScale);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_BonusFlat);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_FinalMult);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Cooldown);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(SetByCaller_Stamina);

	/**************
	 * Events
	 **************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Death);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_Attack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Montage_Dodge);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Input_Attack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Input_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Input_Dodge);

	// 의미 중심 일반 이벤트
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Hit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_ProjectileHit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_DamageApplied);

	// 콤보 관련 이벤트

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_ComboOpen);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Attack_ComboClose);

	/************
	 * GameplayCues
	 ************/
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Hit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Hit_Crit);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_AOE_Start);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_AOE_Loop);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_AOE_End);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameplayCue_Death);

	/************
	* Cooldown Skill
	************/

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Skill);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Dodge);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Block);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown_Attack);

	/************
	* Data
	************/
}