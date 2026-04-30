// Fill out your copyright notice in the Description page of Project Settings.


#include "TDDHUD.h"
#include "Components/TextBlock.h"

void UTDDHUD::UpdateInfo(int32 Stage, int32 Wave, float Time, int32 Life, int32 Remains)
{
	FString StageInfoString = FString::Printf(TEXT("Stage %d - Wave %d"), Stage, Wave);;
	StageInfoText->SetText(FText::FromString(StageInfoString));

	UE_LOG(LogTemp, Warning, TEXT("time: %f"), Time);
	FString TimeString = FString::Printf(TEXT("Time: %d"), FMath::FloorToInt(Time));;
	TimeText->SetText(FText::FromString(TimeString));

	FString LifeString = FString::Printf(TEXT("Life: %d"), Life);;
	LifeText->SetText(FText::FromString(LifeString));

	FString DeliveryString = FString::Printf(TEXT("Remaining Deliveries: %d"), Remains);;
	DeliveryText->SetText(FText::FromString(DeliveryString));
}
