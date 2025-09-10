// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LearningAgentsTrainingEnvironment.h"
#include "LearningAgentsCompletions.h"

#include "BSLA_TrainingEnvironment.generated.h"


class ABSLearningHost;

UCLASS(BlueprintType, Blueprintable)
class BOSSSAMPLE_API UBSLA_TrainingEnvironment : public ULearningAgentsTrainingEnvironment
{
	GENERATED_BODY()
public:
	virtual void GatherAgentReward_Implementation(float& OutReward, const int32 AgentId) override;
	virtual void GatherAgentCompletion_Implementation(ELearningAgentsCompletion& OutCompletion, const int32 AgentId) override;
	virtual void ResetAgentEpisode_Implementation(int32 AgentId) override;
	virtual void OnAgentsManagerTick_Implementation(const TArray<int32>& AgentIds, float DeltaSeconds) override;

public:

	UPROPERTY(BlueprintReadOnly)
	TWeakObjectPtr<ABSLearningHost> LearningHost = nullptr;

	void SetLearningHost(ABSLearningHost* InHost) { LearningHost = InHost; }
};
