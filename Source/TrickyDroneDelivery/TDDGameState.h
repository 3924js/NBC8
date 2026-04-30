//TDDGameState.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "TDDGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(
	FOnTimeChange, 
	int32, Stage,
	int32, Wave,
	float, Time,
	int32, Life,
	int32, Remains);


class ATDDGameMode;
class UTDDGameInstance;

UCLASS()
class TRICKYDRONEDELIVERY_API ATDDGameState : public AGameState
{
	GENERATED_BODY()
public:
	ATDDGameState();
	virtual void BeginPlay() override;

	UFUNCTION(Exec)
	void DeliverPackage();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	int32 MaxBrokenBoxes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	int32 TimePerPackage;

	int32 RemainingLife;
	int32 RemainingDeliveries;
	FTimerHandle DeliveryTimerHandle;
	FTimerHandle UpdateTimerHandle;
	FOnTimeChange OnTimeChange;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = TDDGameInstance)
	int32 CurrentWave;

	void EndTimer();
	void BreakBox();
protected:
	ATDDGameMode* GM;
	UTDDGameInstance* GI;

	void UpdateRemainingDeliveries();
	void UpdateHUD();
};
