//TDDGameState.cpp

#include "TDDGameState.h"
#include "TDDGameMode.h"
#include "TDDGameInstance.h"
#include "DronePlayerController.h"

ATDDGameState::ATDDGameState()
{
}

void ATDDGameState::BeginPlay()
{
	Super::BeginPlay();
	GM = GetWorld()->GetAuthGameMode<ATDDGameMode>();
	GI = GetGameInstance<UTDDGameInstance>();
	RemainingLife = MaxBrokenBoxes;
	CurrentWave = 1;
	UpdateRemainingDeliveries();
}

void ATDDGameState::DeliverPackage() {
	
	RemainingDeliveries--;
	UE_LOG(LogTemp, Warning, TEXT("Package Dissappeared! Remaining %d Deliveries!"), RemainingDeliveries);
	if (RemainingDeliveries <= 0) {
		if (CurrentWave < 3) {
			UE_LOG(LogTemp, Warning, TEXT("wave %d clear!"), CurrentWave);
			CurrentWave++;
			UpdateRemainingDeliveries();
		}
		else {
			GM->StageClear();
		}
	}
	else {
		UpdateHUD();
	}
}

void ATDDGameState::EndTimer()
{
	UE_LOG(LogTemp, Warning, TEXT("TimerEnded!"));
	GM->GameOver();
}

void ATDDGameState::BreakBox()
{
	RemainingLife--;
	UE_LOG(LogTemp, Warning, TEXT("BoxBroken! life: %d"), RemainingLife);
	if (RemainingLife <= 0) {
		GM->GameOver();
	}
	DeliverPackage();
	UpdateHUD();
}

void ATDDGameState::UpdateRemainingDeliveries()
{
	UE_LOG(LogTemp, Warning, TEXT("Reset for new wave"));
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (IsValid(PC)) {
		GM->RespawnPlayer(PC);
	}
	if (IsValid(GM) && IsValid(GI)) {
		RemainingDeliveries = GI->CurrentLevel + CurrentWave - 1;
		UE_LOG(LogTemp, Warning, TEXT("RemainingDeliveries renewed: %d"), RemainingDeliveries);
		GM->SpawnPackages(RemainingDeliveries);
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("unalbe to renew RemainingDeliveries"));
		RemainingDeliveries = 0;
	}

	//Set Timer
	if (GetWorld()->GetTimerManager().IsTimerActive(DeliveryTimerHandle)) {
		GetWorld()->GetTimerManager().ClearTimer(DeliveryTimerHandle);
	}
	GetWorld()->GetTimerManager().SetTimer(DeliveryTimerHandle, this, &ATDDGameState::EndTimer, (TimePerPackage) * RemainingDeliveries, false);

	if (GetWorld()->GetTimerManager().IsTimerActive(UpdateTimerHandle)) {
		GetWorld()->GetTimerManager().ClearTimer(UpdateTimerHandle);
	}
	GetWorld()->GetTimerManager().SetTimer(UpdateTimerHandle, this, &ATDDGameState::UpdateHUD, 1.0, true);

	UpdateHUD();
}

void ATDDGameState::UpdateHUD()
{
	OnTimeChange.Broadcast(GI->CurrentLevel, CurrentWave, GetWorld()->GetTimerManager().GetTimerRemaining(DeliveryTimerHandle), RemainingLife, RemainingDeliveries);
}
