//TDDGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "TDDGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeliveryCountChange, int, PackageCount);
class ADeliveryZone;
class UTDDGameInstance;
class ATDDGameState;

UCLASS()
class TRICKYDRONEDELIVERY_API ATDDGameMode : public AGameMode
{
	GENERATED_BODY()
public:
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	TArray<TSubclassOf<AActor>> Enemies;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	TArray<TSubclassOf<AActor>> DeliveryPackages;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	TArray<TSubclassOf<AActor>> BuildingPrefabs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	float MaxWidth;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	float MaxHeight;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = TTDGameState)
	float GridSize;

	void EnableDelivery();
	UFUNCTION()
	void DisableDelivery(AActor* DestroyedActor);

	void RespawnPlayer(APlayerController* PC);

	void SpawnPackages(int32 Num);

	void GameOver();

	void StageClear();
	void GameClear();

protected:
	virtual void StartPlay() override;

	void CreateTown();

	//int32 Difficulty;
	TArray<AActor*> DeliveryZones;
	int32 EnabledZone;

	UTDDGameInstance* GI;
	ATDDGameState* GS;
};
  