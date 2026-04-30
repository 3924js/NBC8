//DronePlayerController.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DronePlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class UTDDHUD;

UCLASS()
class TRICKYDRONEDELIVERY_API ADronePlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	ADronePlayerController();

	UPROPERTY(EditAnywhere, Category = Input)
	UInputMappingContext* IMC_Drone;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* IA_Move;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* IA_Look;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* IA_Roll;

	UPROPERTY(EditAnywhere, Category = Input)
	UInputAction* IA_Interact;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	TSubclassOf<UTDDHUD> HUDClass;


	virtual void BeginPlay() override;
};
