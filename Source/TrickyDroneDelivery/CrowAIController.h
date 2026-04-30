// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "CrowAIController.generated.h"

/**
 * 
 */
UCLASS()
class TRICKYDRONEDELIVERY_API ACrowAIController : public AAIController
{
	GENERATED_BODY()
public:
	virtual void OnPossess(APawn* InPawn) override;
	UPROPERTY(EditAnywhere, Category = AIController)
	UBehaviorTree* CrowBehaviorTree;
private:
};
