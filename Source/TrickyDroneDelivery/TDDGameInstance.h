 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "TDDGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class TRICKYDRONEDELIVERY_API UTDDGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	virtual void Init() override
	{
		Super::Init();
		CurrentLevel = 1;
	}
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = TDDGameInstance)
	int32 CurrentLevel;
};
