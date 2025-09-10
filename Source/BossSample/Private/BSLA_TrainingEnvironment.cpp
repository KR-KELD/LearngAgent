// Fill out your copyright notice in the Description page of Project Settings.


#include "BSLA_TrainingEnvironment.h"

#include "BSLearningHost.h"



void UBSLA_TrainingEnvironment::GatherAgentReward_Implementation(float& OutReward, const int32 AgentId)
{
	if (LearningHost.IsValid())
	{
		OutReward = LearningHost->GatherConsumeReward(AgentId);
	}
}

void UBSLA_TrainingEnvironment::GatherAgentCompletion_Implementation(ELearningAgentsCompletion& OutCompletion, const int32 AgentId)
{
	if (LearningHost.IsValid())
	{
		OutCompletion = LearningHost->GatherConsumeCompletion(AgentId);
	}
}

void UBSLA_TrainingEnvironment::ResetAgentEpisode_Implementation(int32 AgentId)
{
	if (LearningHost.IsValid())
	{
		LearningHost->RequestResetEpisode(AgentId);
	}
}

void UBSLA_TrainingEnvironment::OnAgentsManagerTick_Implementation(const TArray<int32>& AgentIds, float DeltaSeconds)
{
	if (LearningHost.IsValid())
	{
		LearningHost->RunTrainingTick(DeltaSeconds);
	}
}
