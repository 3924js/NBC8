//Holdable.cpp


#include "Holdable.h"
#include "Drone.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DamageEvents.h"
#include "TDDGameState.h"
#include "TDDGameMode.h"

// Sets default values
AHoldable::AHoldable()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	RootComponent = MeshComp;
	MaxHealth = 3;
	VulnerabilityCooldown = 3.0;
}

void AHoldable::SetHeld(ADrone* WhoGrabs)
{
	Cast<ATDDGameMode>(GetWorld()->GetAuthGameMode())->EnableDelivery();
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

float AHoldable::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (!IsVulnerable) {
		UE_LOG(LogTemp, Warning, TEXT("Attack from %s, but not vulnerable!"), *(DamageCauser->GetName()));
		return 0.0f;
	}
	UE_LOG(LogTemp, Warning, TEXT("Damage from %s!"), *(DamageCauser->GetName()));
	Health--;
	if (Health <= 0) {
		GetWorld()->GetGameState<ATDDGameState>()->BreakBox();
		UE_LOG(LogTemp, Warning, TEXT("OnDestroyed IsBound: %d"), OnDestroyed.IsBound() ? 1 : 0);
		Destroy();
	}
	else {
		MakeInvurnerable();
	}
	return DamageAmount;
}

// Called when the game starts or when spawned
void AHoldable::BeginPlay()
{
	Super::BeginPlay();
	MeshComp->OnComponentHit.AddDynamic(this, &AHoldable::OnHit);
	ATDDGameMode* GM = Cast<ATDDGameMode>(GetWorld()->GetAuthGameMode());
	if (IsValid(GM)) {
		UE_LOG(LogTemp, Warning, TEXT("Gamemode accessed, DisasbleDelivery binded"));
		OnDestroyed.AddDynamic(GM, &ATDDGameMode::DisableDelivery);
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("Gamemode cannot accessed"));
	}
	
	UE_LOG(LogTemp, Warning, TEXT("OnDestroyed IsBound: %d"), OnDestroyed.IsBound() ? 1 : 0);
	MeshComp->SetMaterial(0, VulnerableMaterial);
	Health = MaxHealth;
	IsVulnerable = true;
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
		FDamageEvent DamageEvent;
		TakeDamage(1, DamageEvent,nullptr, this);
	}
}



