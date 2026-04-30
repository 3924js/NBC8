//Crow.cpp


#include "Crow.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Engine/OverlapResult.h"
#include "Drone.h"
#include "Holdable.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACrow::ACrow()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	RootComponent = SphereComp;
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);
	MovementComp = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComp"));
	MovementComp->SetUpdatedComponent(SphereComp);
    AttackInterval = 2.0f;
    //AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

// Called when the game starts or when spawned
void ACrow::BeginPlay()
{
    Super::BeginPlay();
    Base = GetActorLocation();
    IsChasing = false;
    TargetDrone = nullptr;
    CanAttack = true;
    GetWorld()->GetTimerManager().SetTimer(DetectionTimer, this, &ACrow::CheckTargetCondition,DetectionInterval, true);
    SphereComp->OnComponentHit.AddDynamic(this, &ACrow::StopAttack);
}

void ACrow::Charge(FVector Direction){
    if (!MovementComp) return;

    FVector NewMovement = (Direction - GetActorLocation()).GetSafeNormal();// * MovementSpeed;
    MovementComp->AddInputVector(NewMovement);
}

void ACrow::ReturnBase(){
    if (!MovementComp) return;
    if (FVector::Dist(GetActorLocation(), Base) < ArrivalThreshold) {
        //MovementComp->StopMovementImmediately();
        return;
    }
    FVector Direction = (Base - GetActorLocation()).GetSafeNormal();// * MovementSpeed;

    MovementComp->AddInputVector(Direction);
}

void ACrow::CheckTargetCondition(){
    TArray<AActor*> OverlappedActors;
    UKismetSystemLibrary::SphereOverlapActors(
        GetWorld(), Base, SearchRange,
        TArray<TEnumAsByte<EObjectTypeQuery>>(),
        ADrone::StaticClass(),
        TArray<AActor*>{ this },
        OverlappedActors
    );
    //DrawDebugSphere(GetWorld(), Base, SearchRange, 32, FColor::Cyan, false, DetectionInterval);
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
            IsChasing = true;
            return;
        }
    }

    //Failed to Find
    TargetDrone = nullptr;
    IsChasing = false;
}

void ACrow::SetBase() {
	Base = GetActorLocation();
}

void ACrow::StopAttack(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{ 
    AHoldable* HoldableActor = Cast<AHoldable>(OtherActor);
    if (IsValid(HoldableActor) && CanAttack) {
        
        float ImpulseStrength = FVector::DotProduct(GetVelocity(), -Hit.ImpactNormal) * HoldableActor->FindComponentByClass<UStaticMeshComponent>()->GetMass();

        
        CanAttack = false;
        UGameplayStatics::ApplyDamage(HoldableActor, 1,nullptr,this, UDamageType::StaticClass());
        GetWorld()->GetTimerManager().SetTimer(AttackTimer, this, &ACrow::ResumeAttack, AttackInterval, false);
    }
}

void ACrow::ResumeAttack()
{
    CanAttack = true;
}

// Called every frame
void ACrow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    if (!IsChasing)
    {
        FVector Direction = (Base - GetActorLocation()).GetSafeNormal();
        MovementComp->AddInputVector(Direction);
    }
    if (IsChasing)
    {
        if (!CanAttack) return;
        AActor* Target = Cast<ADrone>(TargetDrone)->GetHoldableActor();

        if (!IsValid(Target)) return;
        
        FVector NewMovement = (Target->GetActorLocation()
            - GetActorLocation()).GetSafeNormal() * MovementSpeed;
        UE_LOG(LogTemp, Warning, TEXT("Chasing! %f %f %f"), NewMovement.X, NewMovement.Y, NewMovement.Z);
        Charge(NewMovement);
    }
    else
    {
        ReturnBase();
    }
}

// Called to bind functionality to input
void ACrow::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

