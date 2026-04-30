//DronePlayerController.cpp
#include "DronePlayerController.h"
#include "TDDHUD.h"
#include "TDDGameState.h"

#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"

ADronePlayerController::ADronePlayerController():
	IMC_Drone(nullptr),
	IA_Move(nullptr),
	IA_Look(nullptr)
{
}

void ADronePlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer()) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) {
			if (IMC_Drone != nullptr) {
				Subsystem->AddMappingContext(IMC_Drone, 0);
			}
		}
	}
	if (IsValid(HUDClass)) {
		UTDDHUD* HUDWidget = CreateWidget<UTDDHUD>(this,HUDClass);
		if (IsValid(HUDWidget)) {
			ATDDGameState* GS = GetWorld()->GetGameState<ATDDGameState>();
			if (IsValid(GS)) {
				GS->OnTimeChange.AddDynamic(HUDWidget, &UTDDHUD::UpdateInfo);
			}
			HUDWidget->AddToViewport();
		}
	}
}
