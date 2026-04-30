// Fill out your copyright notice in the Description page of Project Settings.


#include "Kid.h"
#include "DamageCollider.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Drone.h"

// Sets default values
AKid::AKid()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AKid::BeginPlay()
{
	Super::BeginPlay();
	Base = GetActorLocation();
	Destination = GetRandomLocation();
	IsAttacking = false;
	//DrawDebugSphere(GetWorld(), Base, WanderingRange, 32, FColor::Magenta, false, 60);
    GetWorld()->GetTimerManager().SetTimer(DetectionTimer, this, &AKid::CheckTargetCondition, DetectionInterval,true);
    //AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
    UE_LOG(LogTemp, Warning, TEXT("Controller: %s"),
        GetController() ? *GetController()->GetName() : TEXT("NULL"));
    UE_LOG(LogTemp, Warning, TEXT("CharacterMovement Active: %d"),
        GetCharacterMovement()->IsActive());
    UE_LOG(LogTemp, Warning, TEXT("MaxWalkSpeed: %f"),
        GetCharacterMovement()->MaxWalkSpeed);
    UE_LOG(LogTemp, Warning, TEXT("MovementMode: %d"),
        (int32)GetCharacterMovement()->MovementMode);
    
}
// Called every frame
void AKid::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    if (IsAttacking) {
        //DrawDebugLine(GetWorld(), GetActorLocation(), TargetDrone->GetActorLocation(), FColor::Red, false, 0.1);
    }
    else {
        if ((GetActorLocation() - Destination).Length() <= ArrivalDistance) {
            Destination = GetRandomLocation();
        }
        else {
            AddMovementInput((Destination - GetActorLocation()).GetSafeNormal());
            //GetMovementComponent()->AddInputVector((Destination - GetActorLocation()).GetSafeNormal());
        }
    }
}

// Called to bind functionality to input
void AKid::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

FVector AKid::GetRandomLocation()
{
	FVector Direction = FMath::VRand();
	Direction.Z = 0;
	float Distance = FMath::FRandRange(0, WanderingRange);
	FVector NewLocation = Base + Direction * Distance;
	return NewLocation;
}

void AKid::FireProjectile()
{
    if (!IsValid(TargetDrone) || !ProjectileActor) return;

    FVector StartLocation = GetActorLocation() + SpawnOffset;
    FVector TargetLocation = TargetDrone->GetActorLocation() + TargetDrone->GetVelocity() * FireLead;

    FVector OutVelocity;
    bool bSuccess = UGameplayStatics::SuggestProjectileVelocity(this, OutVelocity, StartLocation, TargetLocation, ProjectileSpeed, false, 0.0f, 0.0f, ESuggestProjVelocityTraceOption::DoNotTrace);

    if (!bSuccess) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;

    ADamageCollider* Projectile = GetWorld()->SpawnActor<ADamageCollider>(ProjectileActor, StartLocation,OutVelocity.Rotation(), SpawnParams);

    if (IsValid(Projectile)) {
        Projectile->GetComponentByClass<UProjectileMovementComponent>()->Velocity = OutVelocity;
    }
}

void AKid::CheckTargetCondition() {
    TArray<AActor*> OverlappedActors;
    UKismetSystemLibrary::SphereOverlapActors(GetWorld(), GetActorLocation(), SearchRange, TArray<TEnumAsByte<EObjectTypeQuery>>(), ADrone::StaticClass(), TArray<AActor*>{ this }, OverlappedActors);
    //DrawDebugSphere(GetWorld(), GetActorLocation(), SearchRange, 32, FColor::Cyan, false, DetectionInterval);
    for (AActor* Actor : OverlappedActors) {
        ADrone* Drone = Cast<ADrone>(Actor);
        if (!IsValid(Drone) || !Drone->GetIsHolding()) continue;

        FHitResult Hit;
        FCollisionQueryParams TraceParams;
        TraceParams.AddIgnoredActor(this);
        TraceParams.AddIgnoredActor(Drone);

        bool bHit = GetWorld()->LineTraceSingleByChannel(
            Hit, GetActorLocation(),
            Drone->GetHoldableActor()->GetActorLocation(),
            ECC_Visibility, TraceParams
        );

        if (bHit && Hit.GetActor() == Drone->GetHoldableActor()) {
            TargetDrone = Drone;
            if (!IsAttacking) {  // 처음 감지했을 때만 타이머 시작
                IsAttacking = true;
                GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &AKid::FireProjectile, FireRate, true);
            }
            //IsAttacking = true;
            return;
        }
    }

    //Failed to Find
    TargetDrone = nullptr;
    IsAttacking = false;
    GetWorld()->GetTimerManager().ClearTimer(AttackTimer);
}