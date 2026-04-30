//TDDGameMode.cpp


#include "TDDGameMode.h"
#include "TDDGameInstance.h"
#include "TDDGameState.h"

#include "Kismet/GameplayStatics.h"
#include "DeliveryZone.h"
#include "AIController.h"

void ATDDGameMode::StartPlay()
{
	GI = GetGameInstance<UTDDGameInstance>();
	GS = GetGameState<ATDDGameState>();
	Super::StartPlay();
	CreateTown();
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADeliveryZone::StaticClass(), DeliveryZones);
	UE_LOG(LogTemp, Warning, TEXT("Found EventZones: %d"), DeliveryZones.Num());
	for (AActor* Zone : DeliveryZones) {
		Zone->SetActorHiddenInGame(true);
		Zone->SetActorEnableCollision(false);
	}
	EnabledZone = -1;
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (IsValid(PC)) {
		PC->SetShowMouseCursor(false);
		PC->SetInputMode(FInputModeGameOnly());
	}
}

void ATDDGameMode::CreateTown()
{
	UE_LOG(LogTemp, Warning, TEXT("Creating Town"));
	if (!IsValid(GI)) {
		UE_LOG(LogTemp, Warning, TEXT("GI not valid!"));
		return;
	}
	int WidthIndex = MaxWidth / GridSize;
	int HeightIndex = MaxHeight / GridSize;

	//Set Enemies to spawn
	TMap<FVector2D, int32> EnemyCoordinate;
	for (int i = 1; i < GI->CurrentLevel; i++) {
		for (int j = 0; j < 4; j++) {
			FVector2D NewPoint = FVector2D(FMath::RandRange(-WidthIndex, WidthIndex), FMath::RandRange(-HeightIndex, HeightIndex));
			while (EnemyCoordinate.Contains(NewPoint) || NewPoint == FVector2D::ZeroVector) {
				NewPoint = FVector2D(FMath::RandRange(-WidthIndex, WidthIndex), FMath::RandRange(-HeightIndex, HeightIndex));
			}
			EnemyCoordinate.Add(NewPoint, i - 1);
		}
	}
	//spawn enemies and houses
	for (int i = -WidthIndex; i <= WidthIndex; i++) {
		for (int j = -HeightIndex; j <= HeightIndex; j++) {
			//Spawn enemy
			if (EnemyCoordinate.Contains(FVector2D(i, j))) {
				FActorSpawnParameters SpawnParams;
				SpawnParams.Owner = this;
				AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(Enemies[EnemyCoordinate[FVector2D(i, j)]], FVector((i * GridSize) - GridSize/2, j * GridSize, (EnemyCoordinate[FVector2D(i, j)] == 1) ? 1500 : 0), FRotator::ZeroRotator, SpawnParams);
				if (APawn* Pawn = Cast<APawn>(SpawnedActor))
				{
					AAIController* AIController = GetWorld()->SpawnActor<AAIController>();
					AIController->Possess(Pawn);
				}
				continue;
			}
			//Spawn house
			else {
				if (i == 0 || j == 0) {
					continue;
				}

				if (BuildingPrefabs.IsEmpty()) {
					//UE_LOG(LogTemp, Warning, TEXT("No Building Prefabs! Spawning sphere instead!"));
					DrawDebugSphere(GetWorld(), FVector(i * GridSize, j * GridSize, 0), GridSize / 2, 32, FColor::Green, false, 30);
				}
				else {
					//UE_LOG(LogTemp, Warning, TEXT("Spawning Building Prefabs!"));
					FActorSpawnParameters SpawnParams;
					SpawnParams.Owner = this;
					AActor* EventZone = GetWorld()->SpawnActor<AActor>(BuildingPrefabs[FMath::RandRange(0, BuildingPrefabs.Num() - 1)], FVector(i * GridSize, j * GridSize, 0), FRotator::ZeroRotator, SpawnParams);
				}
			}
		}
	}
}

void ATDDGameMode::SpawnPackages(int32 Num) {
	//Spawn packages
	if (!IsValid(GI)) {
		UE_LOG(LogTemp, Warning, TEXT("GI not valid in SpawnPackages"));
		return;
	}
	for (int i = 0; i < Num; i++)
	{
		FVector SpawnLocation = FVector(FMath::FRandRange(-GridSize / 4, GridSize / 4), FMath::FRandRange(-GridSize / 4, GridSize / 4), 100.f + (i * 10.f));
		GetWorld()->SpawnActor<AActor>(DeliveryPackages[FMath::RandRange(0, GI->CurrentLevel - 1)], SpawnLocation, FRotator::ZeroRotator);
	}
	UE_LOG(LogTemp, Warning, TEXT("Need to Deliver %d packages"), Num);
}

void ATDDGameMode::EnableDelivery() {
	UE_LOG(LogTemp, Warning, TEXT("Delivery zone enabled!"));
	EnabledZone = FMath::RandRange(0, DeliveryZones.Num() - 1);
	DeliveryZones[EnabledZone]->SetActorHiddenInGame(false);
	DeliveryZones[EnabledZone]->SetActorEnableCollision(true);
}

void ATDDGameMode::DisableDelivery(AActor* DestroyedActor) {
	UE_LOG(LogTemp, Warning, TEXT("Delivery zone disabled!"));
	if (EnabledZone >= 0) {
		DeliveryZones[EnabledZone]->SetActorHiddenInGame(true);
		DeliveryZones[EnabledZone]->SetActorEnableCollision(false);
	}
	EnabledZone = -1;
}

void ATDDGameMode::RespawnPlayer(APlayerController* PC) {
	if (!PC) return;

	AActor* StartSpot = FindPlayerStart(PC);
	if (!StartSpot) return;

	APawn* Pawn = PC->GetPawn();
	if (!Pawn) return;

	Pawn->SetActorLocation(StartSpot->GetActorLocation());
	Pawn->SetActorRotation(StartSpot->GetActorRotation());
}

void ATDDGameMode::GameClear()
{
	UE_LOG(LogTemp, Warning, TEXT("GameClear from the game mode!"));
	GI->CurrentLevel = 1;
	UGameplayStatics::OpenLevel(GetWorld(), FName("ClearStage"));
}
void ATDDGameMode::GameOver()
{
	UE_LOG(LogTemp, Warning, TEXT("GameOver from the game mode!"));
	GI->CurrentLevel = 1;
	UGameplayStatics::OpenLevel(GetWorld(), FName("OverStage"));
}

void ATDDGameMode::StageClear()
{
	UE_LOG(LogTemp, Warning, TEXT("StageClear from the game mode!"));
	GI->CurrentLevel++;
	if (GI->CurrentLevel > 3) {
		GameClear();
		return;
	}
	else {
		UGameplayStatics::OpenLevel(GetWorld(), FName("GameStage"));
	}
}
