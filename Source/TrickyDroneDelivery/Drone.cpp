// Drone.cpp
#include "Drone.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
//#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "EnhancedInputComponent.h"
#include "Holdable.h"
#include "DronePlayerController.h"
#include "Camera/CameraComponent.h"

// Sets default values
ADrone::ADrone()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComp"));
	BoxComp->SetSimulatePhysics(false);
	RootComponent = BoxComp;
	

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(RootComponent);

	HoldPoint = CreateDefaultSubobject<UBoxComponent>(TEXT("HoldPoint"));
	HoldPoint->SetupAttachment(RootComponent);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->TargetArmLength = 500.0f;
	SpringArmComp->bUsePawnControlRotation = true;
	SpringArmComp->SetRelativeRotation(FRotator(-10,0,0));
	SpringArmComp->SetupAttachment(RootComponent);

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);


	MovementComp = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComp"));
	MovementComp->SetUpdatedComponent(BoxComp);

	
	PhysicsConstraint = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("PhysicalConstComp"));
	PhysicsConstraint->SetupAttachment(RootComponent);
	
	/*
	PhysicalHandleComp = CreateDefaultSubobject<UPhysicsHandleComponent>(TEXT("PhysicalHandleComp"));
	PhysicalHandleComp->LinearDamping = 200.f;
	PhysicalHandleComp->LinearStiffness = 4000.f;
	PhysicalHandleComp->AngularDamping = 500.f;
	PhysicalHandleComp->AngularStiffness = 8000.f;*/
}

// Called when the game starts or when spawned
void ADrone::BeginPlay()
{
	Super::BeginPlay();
	CurrentDirection = { 0, 0, 0 };
	DesiredDirection = { 0, 0, 0 };
	IsRolling = false;
	IsMoving = false;
	HoldableActor = nullptr;
	IsHolding = false;

	HoldPoint->OnComponentBeginOverlap.AddDynamic(this, &ADrone::MakeReadyToHold);
	HoldPoint->OnComponentEndOverlap.AddDynamic(this, &ADrone::MakeNotReadyToHold);
}

// Called to bind functionality to input
void ADrone::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		if (ADronePlayerController* PlayerController = Cast<ADronePlayerController>(GetController())) {
			if (PlayerController->IA_Move) {
				EnhancedInput->BindAction(PlayerController->IA_Move, ETriggerEvent::Triggered, this, &ADrone::ChangeDesiredVelocity);
				EnhancedInput->BindAction(PlayerController->IA_Move, ETriggerEvent::Completed, this, &ADrone::ResetDesiredVelocity);
			}
			if (PlayerController->IA_Look) {
				EnhancedInput->BindAction(PlayerController->IA_Look, ETriggerEvent::Triggered, this, &ADrone::Look);
			}
			if (PlayerController->IA_Roll) {
				EnhancedInput->BindAction(PlayerController->IA_Roll, ETriggerEvent::Triggered, this, &ADrone::BeginRolling);
				EnhancedInput->BindAction(PlayerController->IA_Roll, ETriggerEvent::Completed, this, &ADrone::EndRolling);
			}
			if (PlayerController->IA_Interact) {
				EnhancedInput->BindAction(PlayerController->IA_Interact, ETriggerEvent::Started, this, &ADrone::Grab);
			}
		}
	}
}

// Called every frame
void ADrone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//Calculate velocity and apply to the movement
	CurrentDirection = FMath::VInterpTo(CurrentDirection, DesiredDirection, DeltaTime, MovementLerpRate);
	AddMovementInput(CurrentDirection);

	//Rotate pawn
	FRotator TargetRotation(0, 0, 0);
	//Pitch, changed by velocity
	if (IsMoving) {
		double TiltDirection = FVector::DotProduct(CurrentDirection, CameraComp->GetForwardVector());
		double RollDirection = FVector::DotProduct(CurrentDirection, CameraComp->GetRightVector());
		TargetRotation.Pitch = -TiltDirection * GetMovementComponent()->GetMaxSpeed() / VelocityTiltRatio;
		TargetRotation.Roll = RollDirection * GetMovementComponent()->GetMaxSpeed() / VelocityTiltRatio;
	}
	else {
		TargetRotation.Pitch = 0;
	}
	//Yaw, always chase the camera.
	TargetRotation.Yaw = CameraComp->GetComponentRotation().Yaw;
	//Roll, reset to 0 while not rolling.
	if (!IsRolling) {
		//TargetRotation.Roll = RollDirection * GetMovementComponent()->GetMaxSpeed() / VelocityTiltRatio;
	}
	else {
		TargetRotation.Roll = GetActorRotation().Roll;
	}
	SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, RotationLerpRate));

	/*
	if (IsHolding && PhysicalHandleComp->GetGrabbedComponent())
	{
		// 드론 기준 홀드 위치 계산 (앞쪽 100cm 예시)
		FVector TargetLocation = GetActorLocation() - GetActorUpVector() * HoldingDistance;
		FRotator TargetRotation = GetActorRotation();

		PhysicalHandleComp->SetTargetLocationAndRotation(TargetLocation, TargetRotation);
	}*/
}

void ADrone::ChangeDesiredVelocity(const FInputActionValue& Value)
{
	if (!Controller) return;
	IsMoving = true;
	//Set desired movement direction to unit vector of local coordinate
	FVector Input = Value.Get<FVector>();
	FVector Direction(0.0);
	if (!FMath::IsNearlyZero(Input.X)) {
		Direction += CameraComp->GetForwardVector() * Input.X;
	}
	if (!FMath::IsNearlyZero(Input.Y)) {
		Direction += CameraComp->GetRightVector() * Input.Y;
	}
	if (!FMath::IsNearlyZero(Input.Z)) {
		Direction += FVector(0,0,Input.Z);
	}
	DesiredDirection = Direction.GetSafeNormal();
}
void ADrone::ResetDesiredVelocity(const FInputActionValue& Value)
{
	if (!Controller) return;
	IsMoving = false;
	//Reset desired movement velocity when the input disaapears
	DesiredDirection = { 0, 0, 0 };
}

void ADrone::Look(const FInputActionValue& Value)
{
	if (!Controller) return;
	//Rotate view using mouse input
	FVector2D Input = Value.Get<FVector2D>();
	if (!FMath::IsNearlyZero(Input.X)) {
		AddControllerYawInput(Input.X);
	}
	if (!FMath::IsNearlyZero(Input.Y)) {
		//limit from -90 to 90 degrees

		float CurrentPitch = FRotator::NormalizeAxis(GetControlRotation().Pitch);
		//if ((Input.Y < 0 && CurrentPitch + Input.Y > -85) || (Input.Y > 0 && CurrentPitch + Input.Y < 85.0)) {
			AddControllerPitchInput(-Input.Y);
		//}
	}
}

void ADrone::BeginRolling(const FInputActionValue& Value)
{
	if (!Controller) return;
	//Add Roll Rotation
	float Input = Value.Get<float>();
	if (!FMath::IsNearlyZero(Input)) {
		AddActorLocalRotation(FRotator(0, 0, Input * RollingSpeed * GetWorld()->GetDeltaSeconds()));
		IsRolling = true;	//Rolling Status
	}
}

void ADrone::EndRolling(const FInputActionValue& Value)
{
	if (!Controller) return;
	//Clear Rolling Status
	IsRolling = false;
}

void ADrone::Grab(const FInputActionValue& Value)
{
	if (IsValid(HoldableActor) && !IsHolding) {
		UE_LOG(LogTemp, Warning, TEXT("Try Grabbing"));
		Hold();
	}
	else {
		UE_LOG(LogTemp, Warning, TEXT("Cannot Hold: %d"), IsHolding);
	}
}


void ADrone::MakeReadyToHold(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->IsA(AHoldable::StaticClass())) {
		HoldableActor = Cast<AHoldable>(OtherActor);
		UE_LOG(LogTemp, Warning, TEXT("Holdable: %s"), *(HoldableActor->GetName()));
	}
}

void ADrone::MakeNotReadyToHold(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!IsHolding) {
		HoldableActor = nullptr;
		UE_LOG(LogTemp, Warning, TEXT("Not Overlapped!"));
	}
}

bool ADrone::GetIsHolding()
{
	return IsHolding;
}

void ADrone::Hold()
{
	if (IsHolding || !IsValid(HoldableActor)) {
		return;
	}
	//HoldableActor->DisablePhysics();
	////HoldableActor->AttachToComponent(HoldPoint,FAttachmentTransformRules::KeepWorldTransform);

	//UE_LOG(LogTemp, Warning, TEXT("can grab: %d"), Target == nullptr);
	/*
	//HoldableActor->SetActorRelativeLocation(FVector(0, 0, HoldingDistance));
	//HoldableActor->SetActorRelativeRotation(FRotator::ZeroRotator);
	//HoldableActor->DisablePhysics();
	//HoldableActor->AttachToComponent(HoldPoint, FAttachmentTransformRules::KeepWorldTransform);
	HoldableActor->SetHeld(this);
	IsHolding = true;*/

	//Set PhysicalConstraint
	UPrimitiveComponent* Target = HoldableActor->FindComponentByClass<UPrimitiveComponent>();
	HoldableActor->SetActorLocation(GetActorLocation() - GetActorUpVector() * HoldingDistance);
	PhysicsConstraint->SetConstrainedComponents(Cast<UPrimitiveComponent>(BoxComp), NAME_None, Target, NAME_None);

	PhysicsConstraint->SetLinearXLimit(LCM_Locked, 0.f);
	PhysicsConstraint->SetLinearYLimit(LCM_Locked, 0.f);
	PhysicsConstraint->SetLinearZLimit(LCM_Locked, 0.f);
	PhysicsConstraint->SetAngularSwing1Limit(ACM_Locked, 0.f);
	PhysicsConstraint->SetAngularSwing2Limit(ACM_Locked, 0.f);
	PhysicsConstraint->SetAngularTwistLimit(ACM_Locked, 0.f);

	HoldableActor->OnDestroyed.AddDynamic(this, &ADrone::Unhold);
	Target->OnComponentHit.AddDynamic(this, &ADrone::OnHoldableCollision);
	BoxComp->OnComponentHit.AddDynamic(this, &ADrone::CollideWhileHolding);
	HoldableActor->SetHeld(this);
	HoldableActorMass = HoldableActor->FindComponentByClass<UStaticMeshComponent>()->GetMass();
	IsHolding = true;

	/*
	UE_LOG(LogTemp, Warning, TEXT("Physical Handle Called!"));
	UPrimitiveComponent* Target = HoldableActor->FindComponentByClass<UPrimitiveComponent>();
	PhysicalHandleComp->GrabComponentAtLocationWithRotation(Target, NAME_None, Target->GetComponentLocation(), Target->GetComponentRotation());
	HoldableActor->OnDestroyed.AddDynamic(this, &ADrone::SeUnholding);
	Target->OnComponentHit.AddDynamic(this, &ADrone::OnHoldableCollision);
	HoldableActor->SetHeld(this);
	IsHolding = true;*/
}

void ADrone::Unhold(AActor* DestroyedActor)
{
	//remove collision dynamic
	if (IsValid(HoldableActor))
	{
		UPrimitiveComponent* Target = HoldableActor->FindComponentByClass<UPrimitiveComponent>();
		if (Target)
		{
			Target->OnComponentHit.RemoveDynamic(this, &ADrone::OnHoldableCollision);
		}
	}
	BoxComp->OnComponentHit.RemoveDynamic(this, &ADrone::CollideWhileHolding);
	IsHolding = false;
	HoldableActor = nullptr;
	//Unset PhysicalConstraint
	PhysicsConstraint->BreakConstraint();
	

	/*
	HoldableActor->OnDestroyed.RemoveDynamic(this, &ADrone::SeUnholding);
	PhysicalHandleComp->ReleaseComponent();
	IsHolding = false;
	HoldableActor = nullptr;*/
}

void ADrone::OnHoldableCollision(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor->IsA(ADrone::StaticClass())) {
		return;
	}
	else {
		MovementComp->Velocity += NormalImpulse * CollisionImpulseTakingRatio;
	}
}

void ADrone::CollideWhileHolding(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	float ImpulseStrength = FVector::DotProduct(GetVelocity(), -Hit.ImpactNormal) * HoldableActorMass;
	UE_LOG(LogTemp, Warning, TEXT("DroneCollided! - %f "), ImpulseStrength);
	if (HoldableActor->GetIsVulnerable() && ImpulseStrength > HoldableActor->GetImpulseDamageThreshold() / 10) {
		UE_LOG(LogTemp, Warning, TEXT("DamageFromDrone!"));
		HoldableActor->AddDamage();
	}
}

