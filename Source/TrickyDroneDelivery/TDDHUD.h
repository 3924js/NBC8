// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDDHUD.generated.h"

/**
 * 
 */
UCLASS()
class TRICKYDRONEDELIVERY_API UTDDHUD : public UUserWidget
{
	GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
    class UTextBlock* StageInfoText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
    class UTextBlock* TimeText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
    class UTextBlock* LifeText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
    class UTextBlock* DeliveryText;

	UFUNCTION()
    void UpdateInfo(int32 Stage, int32 Wave, float Time, int32 Life, int32 Remains);
};
