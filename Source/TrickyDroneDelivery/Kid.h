// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Kid.generated.h"

class ADamageCollider;
class ADrone;
UCLASS()
class TRICKYDRONEDELIVERY_API AKid : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AKid();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float DetectionInterval;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float SearchRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float WanderingRange;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float ArrivalDistance;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float FireRate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float ProjectileSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	float FireLead;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	FVector SpawnOffset;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Kid)
	TSubclassOf<class ADamageCollider> ProjectileActor;

	FVector Base;
	FVector Destination;
	ADrone* TargetDrone;
	FTimerHandle DetectionTimer;
	FTimerHandle AttackTimer;
	
	bool IsAttacking;
	void FireProjectile();
	void CheckTargetCondition();
	FVector GetRandomLocation();
};
