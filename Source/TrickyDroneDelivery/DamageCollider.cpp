// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageCollider.h"
#include "Holdable.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
ADamageCollider::ADamageCollider()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>("MeshComp");
    RootComponent = MeshComp;

    ProjectileComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
    ProjectileComp->InitialSpeed = 1000.0f;
    ProjectileComp->MaxSpeed = 1000.0f;
    ProjectileComp->bRotationFollowsVelocity = true;
}

// Called when the game starts or when spawned
void ADamageCollider::BeginPlay()
{
	Super::BeginPlay();
    GetWorld()->GetTimerManager().SetTimer(LifeTimer, this, &ADamageCollider::EndLifeTimer, Lifespan, false);
    MeshComp->OnComponentHit.AddDynamic(this, &ADamageCollider::OnCollision);
}

void ADamageCollider::EndLifeTimer()
{
    GetWorld()->GetTimerManager().ClearTimer(LifeTimer);
    Destroy();
}

void ADamageCollider::OnCollision(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    UE_LOG(LogTemp, Warning, TEXT("Waterball Collided!"));
    AHoldable* HoldableActor = Cast<AHoldable>(OtherActor);
    if (IsValid(HoldableActor)) {
        UGameplayStatics::ApplyDamage(HoldableActor, 1, nullptr, this, UDamageType::StaticClass());   
    }
    Destroy();
}