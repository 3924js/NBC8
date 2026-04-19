//Holdable.cpp


#include "Holdable.h"
#include "Drone.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
AHoldable::AHoldable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	RootComponent = MeshComp;
	MaxHealth = 3;
	VulnerabilityCooldown = 3.0;
}

void AHoldable::SetHeld(ADrone* WhoGrabs)
{
	MakeInvurnerable();
	IsHeld = true;
	this->Holder = WhoGrabs;
}

bool AHoldable::GetIsHeld()
{
	return IsHeld;
}

bool AHoldable::GetIsVulnerable()
{
	return IsVulnerable;
}

float AHoldable::GetImpulseDamageThreshold()
{
	return ImpulseDamageThreshold;
}

void AHoldable::DisablePhysics()
{
	MeshComp->SetSimulatePhysics(false);
}

// Called when the game starts or when spawned
void AHoldable::BeginPlay()
{
	Super::BeginPlay();
	MeshComp->OnComponentHit.AddDynamic(this, &AHoldable::OnHit);
	MeshComp->SetMaterial(0, VulnerableMaterial);
	Health = MaxHealth;
	IsVulnerable = true;
}



// Called every frame
void AHoldable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
}

void AHoldable::AddDamage()
{
	Health--;
	if (Health <= 0) {
		Destroy();
	}
	else {
		MakeInvurnerable();
	}
}

void AHoldable::MakeInvurnerable() {
	IsVulnerable = false;
	MeshComp->SetMaterial(0, InvulnerableMaterial);
	GetWorld()->GetTimerManager().SetTimer(InvulnerableTimer, this, &AHoldable::MakeVurnerable, VulnerabilityCooldown, false);
}
void AHoldable::MakeVurnerable()
{
	MeshComp->SetMaterial(0, VulnerableMaterial);
	UE_LOG(LogTemp,Warning, TEXT("Timer Finished"));
	IsVulnerable = true;
}

void AHoldable::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor->IsA(ADrone::StaticClass())) {
		if (!IsHeld) {
			OtherActor->AddActorWorldOffset(-GetVelocity() * GetWorld()->GetDeltaSeconds());
		}
		return;
	}
	else if (IsHeld && IsVulnerable && NormalImpulse.Length() > ImpulseDamageThreshold) {
		UE_LOG(LogTemp, Warning, TEXT("Crushed!!! - %s - %f"), *(OtherActor->GetName()), NormalImpulse.Length());
		AddDamage();
	}
}



