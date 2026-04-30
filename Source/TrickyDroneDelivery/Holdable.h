//Holdable.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Holdable.generated.h"

class UStaticMeshComponent;
class ADrone;
UCLASS()
class TRICKYDRONEDELIVERY_API AHoldable : public AActor
{
	GENERATED_BODY()

	// Called every frame
	//virtual void Tick(float DeltaTime) override;
	
public:	
	// Sets default values for this actor's properties
	AHoldable();
	
	void SetHeld(ADrone* WhoGrabs);
	bool GetIsHeld();
	bool GetIsVulnerable();
	float GetImpulseDamageThreshold();
	
	

	void DisablePhysics();

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Holdable)
	UStaticMeshComponent* MeshComp;

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Holdable)
	float ImpulseMinThreshold;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Holdable)
	float ImpulseDamageThreshold;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Holdable)
	float VulnerabilityCooldown;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Holdable)
	int32 MaxHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Holdable)
	UMaterialInterface* VulnerableMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Holdable)
	UMaterialInterface* InvulnerableMaterial;

	int32 Health;
	bool IsVulnerable;
	bool IsHeld;
	ADrone* Holder;

	
	void MakeInvurnerable();
	void MakeVurnerable();
	FTimerHandle InvulnerableTimer;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
