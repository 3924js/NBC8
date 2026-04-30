// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageCollider.generated.h"

class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class TRICKYDRONEDELIVERY_API ADamageCollider : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADamageCollider();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = ADamageCollider)
	UStaticMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = ADamageCollider)
	UProjectileMovementComponent* ProjectileComp;

	UPROPERTY(EditAnywhere,BlueprintReadWrite, Category = DamageCollider)
	float Lifespan;
	FTimerHandle LifeTimer;

	void EndLifeTimer();
	
	UFUNCTION()
	void OnCollision(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
