// Fill out your copyright notice in the Description page of Project Settings.


#include "DeliveryZone.h"
#include "Holdable.h"
#include "Drone.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ADeliveryZone::ADeliveryZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetCollisionProfileName(FName("OverlapAll"));
	MeshComp->OnComponentBeginOverlap.AddDynamic(this, &ADeliveryZone::AcceptDelivery);
}

// Called when the game starts or when spawned
void ADeliveryZone::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADeliveryZone::AcceptDelivery(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//UE_LOG(LogTemp, Warning, TEXT("Package Delivered"));
	if (OtherActor->IsA(AHoldable::StaticClass())) {
		OtherActor->Destroy();
	}
}

// Called every frame
void ADeliveryZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

