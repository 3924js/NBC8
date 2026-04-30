// Drone.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Drone.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
//class UPhysicsHandleComponent;
class UPhysicsConstraintComponent;
class UFloatingPawnMovement;

class AHoldable;
struct FInputActionValue;

UCLASS()
class TRICKYDRONEDELIVERY_API ADrone : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADrone();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	bool GetIsHolding();
	AActor* GetHoldableActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	UBoxComponent* BoxComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	UStaticMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	UBoxComponent* HoldPoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	USpringArmComponent* SpringArmComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	UCameraComponent* CameraComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	UFloatingPawnMovement* MovementComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Drone)
	//UPhysicsHandleComponent* PhysicalHandleComp;
	UPhysicsConstraintComponent* PhysicsConstraint;

	

	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float MovementLerpRate;	//Rate to balance with inertia/DesiredVelocity
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float MovementZeroThreshold;	//Bottom Threshold to clear the roll value
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float RotationLerpRate;		//Rate to rebalance after rolling
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float VelocityTiltRatio;		//Divider to calculate tilt depending on the velocity(angle = GetVelocity()/VelocityTiltRatio)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float RollingSpeed;		//Speed to roll
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float RollZeroThreshold;	//Bottom Threshold to clear the roll value
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float CollisionImpulseTakingRatio;		//How much from NormalImpulse to take on movement.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Movement)
	float HoldingDistance;

	bool IsRolling;			//whether the roll input in on
	bool IsMoving;			//Whether there's movement input;
	AHoldable* HoldableActor;
	float HoldableActorMass;
	bool IsHolding;


	UFUNCTION()
	void ChangeDesiredVelocity(const FInputActionValue& Value);
	UFUNCTION()
	void ResetDesiredVelocity(const FInputActionValue& Value);
	UFUNCTION()
	void Look(const FInputActionValue& Value);
	UFUNCTION()
	void BeginRolling(const FInputActionValue& Value);
	UFUNCTION()
	void EndRolling(const FInputActionValue& Value);
	UFUNCTION()
	void Grab(const FInputActionValue& Value);

	UFUNCTION()
	void MakeReadyToHold(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void MakeNotReadyToHold(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	FVector CurrentDirection;	//Movement Direction
	FVector DesiredDirection;	//Desired Movement Direction with speed

	UFUNCTION()
	void Hold();
	UFUNCTION()
	void Unhold(AActor* DestroyedActor);

	UFUNCTION()
	void OnHoldableCollision(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void CollideWhileHolding(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
