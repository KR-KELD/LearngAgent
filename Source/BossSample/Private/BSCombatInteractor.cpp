
#include "BSCombatInteractor.h"
#include "LearningAgentsObservations.h"
#include "LearningAgentsActions.h"
#include "GameFramework/Actor.h"
#include "BSLearningHost.h"

// ===== 태그 정의 =====
const FName UBSCombatInteractor::TAG_ObsRoot(TEXT("CombatObservation"));
const FName UBSCombatInteractor::TAG_SelfHealth(TEXT("SelfHealth"));
const FName UBSCombatInteractor::TAG_EnemyHealth(TEXT("EnemyHealth"));
const FName UBSCombatInteractor::TAG_DistanceToEnemy(TEXT("DistanceToEnemy"));
const FName UBSCombatInteractor::TAG_DirToEnemy(TEXT("DirToEnemy"));
const FName UBSCombatInteractor::TAG_IsBlocking(TEXT("IsBlocking"));
const FName UBSCombatInteractor::TAG_IsDodging(TEXT("IsDodging"));
const FName UBSCombatInteractor::TAG_IsAlive(TEXT("IsAlive"));
const FName UBSCombatInteractor::TAG_IsInArena(TEXT("IsInArena"));

const FName UBSCombatInteractor::TAG_Stamina(TEXT("Stamina"));
const FName UBSCombatInteractor::TAG_CD_Attack(TEXT("CD_Attack"));
const FName UBSCombatInteractor::TAG_CD_Dodge(TEXT("CD_Dodge"));
const FName UBSCombatInteractor::TAG_CD_Block(TEXT("CD_Block"));
const FName UBSCombatInteractor::TAG_CanAttack(TEXT("CanAttack"));
const FName UBSCombatInteractor::TAG_CanDodge(TEXT("CanDodge"));
const FName UBSCombatInteractor::TAG_CanBlock(TEXT("CanBlock"));

const FName UBSCombatInteractor::TAG_ActionRoot(TEXT("Action"));
const FName UBSCombatInteractor::TAG_Move(TEXT("MoveAction"));
const FName UBSCombatInteractor::TAG_CombatAction(TEXT("CombatAction"));

// ===== 스키마 정의 =====
void UBSCombatInteractor::SpecifyAgentObservation_Implementation(
	FLearningAgentsObservationSchemaElement& OutObservationSchemaElement,
	ULearningAgentsObservationSchema* InObservationSchema)
{
	// 1) Leaf 관측 선언(스케일 포함 실수 + 방향)
	const auto E_Self = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_SelfHealth);
	const auto E_Enemy = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_EnemyHealth);
	const auto E_Dist = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_DistanceToEnemy);
	const auto E_Dir = ULearningAgentsObservations::SpecifyDirectionObservation(InObservationSchema, TAG_DirToEnemy);
	const auto E_Block = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_IsBlocking);
	const auto E_Dodge = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_IsDodging);
	const auto E_Alive = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_IsAlive);
	const auto E_InArena = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_IsInArena);

	const auto E_Stamina = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_Stamina);
	const auto E_CD_Attack = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_CD_Attack);
	const auto E_CD_Dodge = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_CD_Dodge);
	const auto E_CD_Block = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_CD_Block);
	const auto E_CanAttack = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_CanAttack);
	const auto E_CanDodge = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_CanDodge);
	const auto E_CanBlock = ULearningAgentsObservations::SpecifyFloatObservation(InObservationSchema, 1.0f, TAG_CanBlock);


	TArray<FName> Names = 
	{ 
		TAG_SelfHealth,
		TAG_EnemyHealth,
		TAG_DistanceToEnemy,
		TAG_DirToEnemy,
		TAG_IsBlocking,
		TAG_IsDodging,
		TAG_IsAlive, 
		TAG_IsInArena, 
		TAG_Stamina,
		TAG_CD_Attack,
		TAG_CD_Dodge,
		TAG_CD_Block,
		TAG_CanAttack,
		TAG_CanDodge,
		TAG_CanBlock,
	};

	TArray<FLearningAgentsObservationSchemaElement> Elems =
	{
		E_Self,
		E_Enemy,
		E_Dist,
		E_Dir, 
		E_Block,
		E_Dodge, 
		E_Alive,
		E_InArena,
		E_Stamina,
		E_CD_Attack,
		E_CD_Dodge,
		E_CD_Block,
		E_CanAttack,
		E_CanDodge,
		E_CanBlock,
	};

	// 2) Struct 관측으로 묶어서 루트로 지정
	OutObservationSchemaElement =
		ULearningAgentsObservations::SpecifyStructObservationFromArrays(
			InObservationSchema, Names, Elems, TAG_ObsRoot);
}

void UBSCombatInteractor::SpecifyAgentAction_Implementation(
	FLearningAgentsActionSchemaElement& OutActionSchemaElement,
	ULearningAgentsActionSchema* InActionSchema)
{
	const float MoveScale = 1.0f;
	const auto A_Move = ULearningAgentsActions::SpecifyContinuousAction(InActionSchema, /*Size=*/2, /*Scale=*/MoveScale, /*Tag=*/TAG_Move);

	// 이산 스킬 (0:None, 1:Attack, 2:Block, 3:Dodge)
	const int32 NumSkillOptions = 4;
	TArray<float> Priors; // 비우면 균등
	const auto A_Skill = ULearningAgentsActions::SpecifyExclusiveDiscreteAction(InActionSchema, NumSkillOptions, Priors, TAG_CombatAction);

	// 루트 Struct 액션으로 묶기
	TArray<FName> Names{ TAG_Move, TAG_CombatAction };
	TArray<FLearningAgentsActionSchemaElement> Elems{ A_Move, A_Skill };

	OutActionSchemaElement = ULearningAgentsActions::SpecifyStructActionFromArrays(InActionSchema, Names, Elems, TAG_ActionRoot);
}

// ===== 관측 수집 =====
void UBSCombatInteractor::GatherAgentObservation_Implementation(
	FLearningAgentsObservationObjectElement& OutObservationObjectElement,
	ULearningAgentsObservationObject* InObservationObject,
	const int32 AgentId)
{
	if (LearningHost.IsValid())
	{
		LearningHost->BuildObservationForAgent(OutObservationObjectElement, InObservationObject, AgentId);
	}
	
}

void UBSCombatInteractor::GatherAgentObservations_Implementation(
	TArray<FLearningAgentsObservationObjectElement>& OutObservationObjectElements,
	ULearningAgentsObservationObject* InObservationObject,
	const TArray<int32>& AgentIds)
{
	OutObservationObjectElements.Reset();
	OutObservationObjectElements.Reserve(AgentIds.Num());

	for (int32 AgentId : AgentIds)
	{
		FLearningAgentsObservationObjectElement Elem;
		if (LearningHost.IsValid())
		{
			LearningHost->BuildObservationForAgent(Elem, InObservationObject, AgentId);
		}
		OutObservationObjectElements.Add(Elem);
	}
}

// ===== 액션 적용 =====
void UBSCombatInteractor::PerformAgentAction_Implementation(
	const ULearningAgentsActionObject* InActionObject,
	const FLearningAgentsActionObjectElement& InActionObjectElement,
	const int32 AgentId)
{
	TMap<FName, FLearningAgentsActionObjectElement> Children;
	ULearningAgentsActions::GetStructAction(/*Out*/ Children, InActionObject, InActionObjectElement, /*Tag=*/TAG_ActionRoot);

	const FLearningAgentsActionObjectElement* MoveElem = Children.Find(TAG_Move);
	const FLearningAgentsActionObjectElement* SkillElem = Children.Find(TAG_CombatAction);

	TArray<float> Move;     // 기대 길이 2 → [X, Y]
	if (MoveElem)
	{
		ULearningAgentsActions::GetContinuousAction(Move, InActionObject, *MoveElem, TAG_Move);

	}

	float MoveX = (Move.Num() > 0) ? Move[0] : 0.f;
	float MoveY = (Move.Num() > 1) ? Move[1] : 0.f;

	int32 Skill = 0;
	if (SkillElem)
	{
		ULearningAgentsActions::GetExclusiveDiscreteAction(
			/*OutIndex*/ Skill,
			/*Object*/  InActionObject,
			/*Element*/ *SkillElem,
			/*Tag*/     TAG_CombatAction,
			/*VisualLoggerEnabled*/ false,
			/*VisualLoggerListener*/ nullptr,
			/*VisualLoggerAgentId*/ AgentId);
	}

	// 실제 적용은 외부에 위임(프로젝트에 맞는 캐릭터 입력 바인딩)
	if (LearningHost.IsValid())
	{
		LearningHost->RequestMoveAction(AgentId, MoveX, MoveY);
		LearningHost->RequestCombatAction(AgentId, Skill);
	}
}

void UBSCombatInteractor::PerformAgentActions_Implementation(
	const ULearningAgentsActionObject* InActionObject,
	const TArray<FLearningAgentsActionObjectElement>& InActionObjectElements,
	const TArray<int32>& AgentIds)
{
	// UE5.6 시그니처: (const ULearningAgentsActionObject*, const TArray<Elem>&, const TArray<int32>&)  :contentReference[oaicite:6]{index=6}
	const int32 N = FMath::Min(InActionObjectElements.Num(), AgentIds.Num());
	for (int32 i = 0; i < N; ++i)
	{
		PerformAgentAction_Implementation(InActionObject, InActionObjectElements[i], AgentIds[i]);
	}
}

void UBSCombatInteractor::MakeAgentActionModifier_Implementation(FLearningAgentsActionModifierElement& OutActionModifierElement, ULearningAgentsActionModifier* InActionModifier, const ULearningAgentsObservationObject* InObservationObject, const FLearningAgentsObservationObjectElement& InObservationObjectElement, const int32 AgentId)
{
	if (!LearningHost.IsValid())
	{
		return;
	}
	// 0:Idle, 1:Attack, 2:Block, 3:Dodge
	TArray<int32> MaskedCombatAction;
	LearningHost->GetMaskedSkillIndices(MaskedCombatAction, AgentId);
	TArray<bool> MaskedMove = { false,false };
	TArray<float> MaskedValues = { 0.0f,0.0f };

	const FLearningAgentsActionModifierElement M_Skill = ULearningAgentsActions::MakeExclusiveDiscreteActionModifier(InActionModifier, MaskedCombatAction, TAG_CombatAction);
	const FLearningAgentsActionModifierElement M_Move = ULearningAgentsActions::MakeContinuousActionModifier(InActionModifier, MaskedMove, MaskedValues, TAG_Move);

	TArray<FName> Names{ TAG_Move, TAG_CombatAction };
	TArray<FLearningAgentsActionModifierElement> Elems{ M_Move, M_Skill };

	OutActionModifierElement = ULearningAgentsActions::MakeStructActionModifierFromArrays(InActionModifier, Names, Elems, TAG_ActionRoot);
}

void UBSCombatInteractor::MakeAgentActionModifiers_Implementation(TArray<FLearningAgentsActionModifierElement>& OutActionModifierElements, ULearningAgentsActionModifier* InActionModifier, const ULearningAgentsObservationObject* InObservationObject, const TArray<FLearningAgentsObservationObjectElement>& InObservationObjectElements, const TArray<int32>& AgentIds)
{
	OutActionModifierElements.Reset();
	OutActionModifierElements.Reserve(AgentIds.Num());
	const int32 N = AgentIds.Num();
	for (int32 i = 0; i < N; ++i)
	{
		FLearningAgentsActionModifierElement Elem;
		MakeAgentActionModifier_Implementation(Elem, InActionModifier, InObservationObject, InObservationObjectElements[i], AgentIds[i]);
		OutActionModifierElements.Add(Elem);
	}
}

