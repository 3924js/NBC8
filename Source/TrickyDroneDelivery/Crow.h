//Crow.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Crow.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UFloatingPawnMovement;
class ADrone;

UCLASS()
class TRICKYDRONEDELIVERY_API ACrow : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACrow();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Crow)
	USphereComponent* SphereComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Crow)
	UStaticMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Crow)
	UFloatingPawnMovement* MovementComp;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	float SearchRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	float ChaseRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	float MovementSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	float ArrivalThreshold;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	float DetectionInterval;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	float AttackInterval;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	FVector Base;
	AActor* TargetDrone;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Crow)
	bool IsChasing;
	FTimerHandle DetectionTimer;
	bool CanAttack;
	FTimerHandle AttackTimer;

	UFUNCTION(BlueprintCallable, Category = Crow)
	void Charge(FVector Direction);

	UFUNCTION(BlueprintCallable, Category = Crow)
	void ReturnBase();

	UFUNCTION(BlueprintCallable, Category = Crow)
	void CheckTargetCondition();

	UFUNCTION(BlueprintCallable, Category = Crow)
	void SetBase();


	UFUNCTION()
	void StopAttack(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	void ResumeAttack();
};
