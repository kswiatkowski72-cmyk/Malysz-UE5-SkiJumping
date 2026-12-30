#include "SkiJumper.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

ASkiJumper::ASkiJumper()
{
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BaseMatAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (BaseMatAsset.Succeeded())
	{
		BaseMaterial = BaseMatAsset.Object;
	}

	// 1. Tu³ów skoczka (czerwony kombinezon)
	JumperMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("JumperMesh"));
	RootComponent = JumperMesh;
	if (CylinderAsset.Succeeded()) JumperMesh->SetStaticMesh(CylinderAsset.Object);
	JumperMesh->SetRelativeScale3D(FVector(0.32f, 0.42f, 1.0f));
	JumperMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	// 2. Kask skoczka (proporcjonalna bia³a kula na szczycie tu³owia)
	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
	HeadMesh->SetupAttachment(JumperMesh);
	if (SphereAsset.Succeeded()) HeadMesh->SetStaticMesh(SphereAsset.Object);
	HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 62.0f));
	HeadMesh->SetRelativeScale3D(FVector(0.85f, 0.65f, 0.28f));
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 3. Lewa narta (po³¹czona bezpoœrednio ze stopami skoczka!)
	LeftSkiMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftSkiMesh"));
	LeftSkiMesh->SetupAttachment(JumperMesh);
	if (CubeAsset.Succeeded()) LeftSkiMesh->SetStaticMesh(CubeAsset.Object);
	LeftSkiMesh->SetRelativeLocation(FVector(35.0f, -22.0f, -48.0f));
	LeftSkiMesh->SetRelativeScale3D(FVector(6.2f, 0.24f, 0.04f));
	LeftSkiMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 4. Prawa narta (po³¹czona bezpoœrednio ze stopami skoczka!)
	RightSkiMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightSkiMesh"));
	RightSkiMesh->SetupAttachment(JumperMesh);
	if (CubeAsset.Succeeded()) RightSkiMesh->SetStaticMesh(CubeAsset.Object);
	RightSkiMesh->SetRelativeLocation(FVector(35.0f, 22.0f, -48.0f));
	RightSkiMesh->SetRelativeScale3D(FVector(6.2f, 0.24f, 0.04f));
	RightSkiMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ASkiJumper::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (!BaseMaterial) return;

	auto SetMeshColor = [&](UStaticMeshComponent* Mesh, FLinearColor Color)
		{
			if (Mesh)
			{
				UMaterialInstanceDynamic* DynMat = Mesh->CreateDynamicMaterialInstance(0, BaseMaterial);
				if (DynMat)
				{
					DynMat->SetVectorParameterValue(TEXT("Color"), Color);
				}
			}
		};

	SetMeshColor(JumperMesh, FLinearColor(0.85f, 0.05f, 0.05f, 1.0f));
	SetMeshColor(HeadMesh, FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
	SetMeshColor(LeftSkiMesh, FLinearColor(1.0f, 0.8f, 0.05f, 1.0f));
	SetMeshColor(RightSkiMesh, FLinearColor(1.0f, 0.8f, 0.05f, 1.0f));
}

void ASkiJumper::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	RestartJump();
}

void ASkiJumper::RestartJump()
{
	SetActorLocation(StartLocation);
	SetActorRotation(FRotator(-35.0f, 0.0f, 0.0f));
	CurrentPitchAngle = -35.0f;
	JumpDistanceMeters = 0.0f;
	CurrentState = EJumperState::InRun;

	if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
	if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);

	Velocity = FVector(400.0f, 0.0f, -200.0f);
	CurrentWind = FMath::FRandRange(-3.0f, 3.5f);

	if (GEngine)
	{
		GEngine->ClearOnScreenDebugMessages();
		FString WindDirection = (CurrentWind >= 0.0f) ? TEXT("pod narty") : TEXT("w plecy");
		GEngine->AddOnScreenDebugMessage(2, 15.0f, FColor::Yellow, FString::Printf(TEXT("Wiatr: %.1f m/s (%s) | R = Restart | ESC = Wyjscie"), FMath::Abs(CurrentWind), *WindDirection));
	}
}

void ASkiJumper::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentState == EJumperState::InRun)
	{
		if (Velocity.X < 2500.0f)
		{
			Velocity.X += 450.0f * DeltaTime;
		}
		Velocity.Z -= Gravity * DeltaTime;

		float SpeedKmh = (Velocity.Size() / 100.0f) * 3.6f;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::White, FString::Printf(TEXT("Predkosc: %.1f km/h"), SpeedKmh));
		}
	}
	else if (CurrentState == EJumperState::InFlight)
	{
		float OptimalAngle = -18.0f;
		float AngleDifference = FMath::Abs(CurrentPitchAngle - OptimalAngle);

		float LiftMultiplier = FMath::Clamp(1.0f - (AngleDifference / 45.0f), 0.1f, 1.0f);
		float WindBonus = CurrentWind * 45.0f;
		float LiftForce = (Velocity.X * 0.28f * LiftMultiplier) + WindBonus;

		Velocity.Z += (LiftForce - Gravity * 0.85f) * DeltaTime;
		Velocity.X -= (140.0f * (1.0f - LiftMultiplier * 0.4f)) * DeltaTime;

		FRotator NewRotation = FRotator(CurrentPitchAngle - 45.0f, 0.0f, 0.0f);
		SetActorRotation(NewRotation);

		// Narty rozchylone w "V" i uniesione lekko w górê wzd³u¿ sylwetki
		if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator(35.0f, -16.0f, 0.0f));
		if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator(35.0f, 16.0f, 0.0f));

		float DistanceCm = FVector::Dist(TakeoffLocation, GetActorLocation());
		JumpDistanceMeters = DistanceCm / 100.0f;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Cyan, FString::Printf(TEXT("Kat: %.1f | Odleglosc: %.1f m"), CurrentPitchAngle, JumpDistanceMeters));
		}
	}

	FHitResult Hit;
	AddActorWorldOffset(Velocity * DeltaTime, true, &Hit);

	if (Hit.bBlockingHit)
	{
		if (CurrentState == EJumperState::InRun)
		{
			FVector SlideVector = FVector::VectorPlaneProject(Velocity * DeltaTime, Hit.Normal);
			AddActorWorldOffset(SlideVector, true);
			Velocity.Z = -150.0f;
		}
		else if (CurrentState == EJumperState::InFlight)
		{
			CurrentState = EJumperState::Landed;
			Velocity = FVector::ZeroVector;

			SetActorRotation(FRotator(-35.0f, 0.0f, 0.0f));
			if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
			if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green, FString::Printf(TEXT("WYLADOWANO! Wynik: %.1f m! (R = kolejny skok)"), JumpDistanceMeters));
			}
		}
	}
}

void ASkiJumper::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAction("JumpAction", IE_Pressed, this, &ASkiJumper::ActionPressed);
	PlayerInputComponent->BindAction("RestartAction", IE_Pressed, this, &ASkiJumper::RestartJump);
	PlayerInputComponent->BindAxis("PitchAxis", this, &ASkiJumper::PitchInput);
}

void ASkiJumper::ActionPressed()
{
	if (CurrentState == EJumperState::InRun)
	{
		CurrentState = EJumperState::InFlight;
		TakeoffLocation = GetActorLocation();
		CurrentPitchAngle = -15.0f;
		Velocity.Z = JumpForce;
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("WYBICIE!"));
	}
	else if (CurrentState == EJumperState::InFlight)
	{
		CurrentPitchAngle = 0.0f;
	}
}

void ASkiJumper::PitchInput(float AxisValue)
{
	if (CurrentState == EJumperState::InFlight && AxisValue != 0.0f)
	{
		CurrentPitchAngle += AxisValue * PitchSensitivity * GetWorld()->GetDeltaSeconds();
		CurrentPitchAngle = FMath::Clamp(CurrentPitchAngle, -60.0f, 45.0f);
	}
}
