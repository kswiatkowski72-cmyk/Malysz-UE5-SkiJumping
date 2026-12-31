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
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BaseMatAsset(TEXT("/Game/M_Snieg.M_Snieg"));
	if (BaseMatAsset.Succeeded())
	{
		BaseMaterial = BaseMatAsset.Object;
	}

	JumperMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("JumperMesh"));
	RootComponent = JumperMesh;
	if (CylinderAsset.Succeeded()) JumperMesh->SetStaticMesh(CylinderAsset.Object);
	JumperMesh->SetRelativeScale3D(FVector(0.32f, 0.42f, 1.0f));
	JumperMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
	HeadMesh->SetupAttachment(JumperMesh);
	if (SphereAsset.Succeeded()) HeadMesh->SetStaticMesh(SphereAsset.Object);
	HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 62.0f));
	HeadMesh->SetRelativeScale3D(FVector(0.85f, 0.65f, 0.28f));
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	LeftSkiMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftSkiMesh"));
	LeftSkiMesh->SetupAttachment(JumperMesh);
	if (CubeAsset.Succeeded()) LeftSkiMesh->SetStaticMesh(CubeAsset.Object);
	LeftSkiMesh->SetRelativeLocation(FVector(35.0f, -22.0f, -48.0f));
	LeftSkiMesh->SetRelativeScale3D(FVector(6.2f, 0.24f, 0.04f));
	LeftSkiMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	RightSkiMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightSkiMesh"));
	RightSkiMesh->SetupAttachment(JumperMesh);
	if (CubeAsset.Succeeded()) RightSkiMesh->SetStaticMesh(CubeAsset.Object);
	RightSkiMesh->SetRelativeLocation(FVector(35.0f, 22.0f, -48.0f));
	RightSkiMesh->SetRelativeScale3D(FVector(6.2f, 0.24f, 0.04f));
	RightSkiMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// 5. Fizyczna belka startowa pod siedzeniem skoczka
	StartGateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StartGateMesh"));
	StartGateMesh->SetupAttachment(RootComponent); // Tymczasowo podpiêta, od³¹czymy j¹ w BeginPlay
	if (CubeAsset.Succeeded()) StartGateMesh->SetStaticMesh(CubeAsset.Object);
	StartGateMesh->SetRelativeScale3D(FVector(0.3f, 2.5f, 0.25f));
	StartGateMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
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
	SetMeshColor(StartGateMesh, FLinearColor(1.0f, 0.4f, 0.0f, 1.0f));
}

void ASkiJumper::BeginPlay()
{
	Super::BeginPlay();
	// Pozycja postawiona na mapie to najwy¿sza belka nr 15
	TopGateLocation = GetActorLocation();
	StartGateMesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	Leaderboard.Add({ TEXT("S. Hannawald"), 126.5f, 128.2f });
	Leaderboard.Add({ TEXT("J. Ahonen"), 121.0f, 118.8f });
	Leaderboard.Add({ TEXT("M. Schmitt"), 115.5f, 108.4f });
	Leaderboard.Add({ TEXT("K. Stoch"), 110.0f, 99.0f });

	RestartJump();
}

void ASkiJumper::UpdateGatePosition()
{
	// Obliczamy pozycjê na rozbiegu dla wybranej belki (15 = najwy¿ej, 1 = najni¿ej)
	// Rozbieg ma nachylenie 35 stopni, ka¿da belka przesuwa skoczka o 250 cm wzd³u¿ toru
	int32 StepsDown = 15 - CurrentGate;
	float SlopeAngleRad = FMath::DegreesToRadians(35.0f);
	float StepDistance = 250.0f;

	FVector Offset;
	Offset.X = StepsDown * StepDistance * FMath::Cos(SlopeAngleRad);
	Offset.Y = 0.0f;
	Offset.Z = -StepsDown * StepDistance * FMath::Sin(SlopeAngleRad);

	SetActorLocation(TopGateLocation + Offset);
	if (StartGateMesh)
	{
		StartGateMesh->SetWorldLocation(TopGateLocation + Offset + FVector(-30.0f, 0.0f, -20.0f));
		StartGateMesh->SetWorldRotation(FRotator(-35.0f, 0.0f, 0.0f));
	}

}

void ASkiJumper::GateUp()
{
	if (CurrentState == EJumperState::OnGate && CurrentGate < 15)
	{
		CurrentGate++;
		UpdateGatePosition();
	}
}

void ASkiJumper::GateDown()
{
	if (CurrentState == EJumperState::OnGate && CurrentGate > 1)
	{
		CurrentGate--;
		UpdateGatePosition();
	}
}

void ASkiJumper::RestartJump()
{
	CurrentState = EJumperState::OnGate;
	Velocity = FVector::ZeroVector;
	CurrentPitchAngle = -35.0f;
	JumpDistanceMeters = 0.0f;
	bTelemarkPrepared = false;
	bIsGrounded = false;

	SetActorRotation(FRotator(-35.0f, 0.0f, 0.0f));
	if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
	if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);

	UpdateGatePosition();
	CurrentWind = FMath::FRandRange(-3.0f, 3.5f);
}

void ASkiJumper::ShowLeaderboard()
{
	if (!GEngine) return;

	GEngine->AddOnScreenDebugMessage(10, 12.0f, FColor::Orange, TEXT("=== TABELA WYNIKOW (TOP 5) ==="));
	int32 MaxRows = FMath::Min(5, Leaderboard.Num());
	for (int32 i = 0; i < MaxRows; i++)
	{
		FString RowText = FString::Printf(TEXT("%d. %s - %.1f m (%.1f pkt)"),
			i + 1, *Leaderboard[i].PlayerName, Leaderboard[i].Distance, Leaderboard[i].TotalPoints);
		FColor RowColor = (Leaderboard[i].PlayerName.Contains(TEXT("Ty"))) ? FColor::Green : FColor::White;
		GEngine->AddOnScreenDebugMessage(11 + i, 12.0f, RowColor, RowText);
	}
}

void ASkiJumper::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 1. Stan: Siedzenie na belce startowej
	if (CurrentState == EJumperState::OnGate)
	{
		if (GEngine)
		{
			FString WindDirection = (CurrentWind >= 0.0f) ? TEXT("pod narty") : TEXT("w plecy");
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Yellow,
				FString::Printf(TEXT("BELKA: %d / 15 (Strzalki Gora/Dol = zmiana) | Wiatr: %.1f m/s (%s) | SPACJA = START!"),
					CurrentGate, FMath::Abs(CurrentWind), *WindDirection));
		}
		return; // Skoczek stoi nieruchomo na belce do czasu wciœniêcia Spacji!
	}

	// 2. Stan: Zjazd po rozbiegu
	if (CurrentState == EJumperState::InRun)
	{
		// Przyspieszanie wzd³u¿ toru (maksymalna prêdkoœæ zale¿na od oporu powietrza)
		if (Velocity.X < 2600.0f)
		{
			Velocity.X += 480.0f * DeltaTime;
		}
		// Ograniczona grawitacja dociskaj¹ca do toru (zapobiega wystrzeleniu w kosmos)
		Velocity.Z = FMath::Max(Velocity.Z - Gravity * DeltaTime, -1200.0f);

		float SpeedKmh = (Velocity.Size() / 100.0f) * 3.6f;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::White,
				FString::Printf(TEXT("Belka: %d | Predkosc na najezdzie: %.1f km/h | SPACJA = WYBICIE"), CurrentGate, SpeedKmh));
		}
	}
	// 3. Stan: Lot w powietrzu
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

		if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator(35.0f, -16.0f, 0.0f));
		if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator(35.0f, 16.0f, 0.0f));

		float DistanceCm = FVector::Dist(TakeoffLocation, GetActorLocation());
		JumpDistanceMeters = DistanceCm / 100.0f;

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Cyan,
				FString::Printf(TEXT("Kat: %.1f | Odleglosc: %.1f m"), CurrentPitchAngle, JumpDistanceMeters));
		}
	}

	// Wykonanie ruchu i sprawdzenie kontaktu z pod³o¿em
	FHitResult Hit;
	AddActorWorldOffset(Velocity * DeltaTime, true, &Hit);

	if (Hit.bBlockingHit)
	{
		bIsGrounded = true; // Narty dotykaj¹ nawierzchni!

		if (CurrentState == EJumperState::InRun)
		{
			// Œlizg po powierzchni rozbiegu z blokad¹ przed przypadkowym podskokiem
			FVector SlideVector = FVector::VectorPlaneProject(Velocity * DeltaTime, Hit.Normal);
			SlideVector.Z = FMath::Min(SlideVector.Z, 0.0f);
			AddActorWorldOffset(SlideVector, true);
			Velocity.Z = -150.0f;

			// Automatyczne dopasowanie k¹ta pochylenia sylwetki do nachylenia rozbiegu lub progu!
			float SurfacePitch = Hit.Normal.Rotation().Pitch - 90.0f;
			SetActorRotation(FRotator(SurfacePitch, 0.0f, 0.0f));
		}
		else if (CurrentState == EJumperState::InFlight)
		{
			CurrentState = EJumperState::Landed;
			Velocity = FVector::ZeroVector;

			SetActorRotation(FRotator(-35.0f, 0.0f, 0.0f));
			if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
			if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);

			// Punkty: im ni¿sza belka, tym wiêksza rekompensata (+1.5 pkt za ka¿d¹ belkê poni¿ej 15)!
			float GateBonus = (15 - CurrentGate) * 1.5f;
			float StylePoints = bTelemarkPrepared ? 55.5f : 48.0f;
			float Points = 60.0f + ((JumpDistanceMeters - 120.0f) * 1.8f) + StylePoints + GateBonus;
			Points = FMath::Max(0.0f, Points);

			Leaderboard.Add({ TEXT("Ty (Malysz)"), JumpDistanceMeters, Points });
			Leaderboard.Sort([](const FJumpRecord& A, const FJumpRecord& B) {
				return A.TotalPoints > B.TotalPoints;
				});

			if (GEngine)
			{
				FString LandingType = bTelemarkPrepared ? TEXT("TELEMARK!") : TEXT("Na dwie nogi");
				GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green,
					FString::Printf(TEXT("WYLADOWANO (%s): %.1f m | Nota: %.1f pkt (Belka %d) | R = Powrot na belke"),
						*LandingType, JumpDistanceMeters, Points, CurrentGate));
			}
			ShowLeaderboard();
		}
	}
	else
	{
		// Skoczek straci³ kontakt z pod³o¿em (np. przejecha³ próg bez wybicia!)
		bIsGrounded = false;

		if (CurrentState == EJumperState::InRun)
		{
			// Jeœli przejecha³ próg i nie zd¹¿y³ siê wybiæ - przechodzi w spóŸniony lot bez si³y wybicia!
			CurrentState = EJumperState::InFlight;
			TakeoffLocation = GetActorLocation();
			CurrentPitchAngle = -10.0f;
			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("SPOZNIONE WYBICIE!"));
		}
	}
}
void ASkiJumper::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAction("JumpAction", IE_Pressed, this, &ASkiJumper::ActionPressed);
	PlayerInputComponent->BindAction("RestartAction", IE_Pressed, this, &ASkiJumper::RestartJump);
	PlayerInputComponent->BindAction("ScoreboardAction", IE_Pressed, this, &ASkiJumper::ShowLeaderboard);
	PlayerInputComponent->BindAction("GateUpAction", IE_Pressed, this, &ASkiJumper::GateUp);
	PlayerInputComponent->BindAction("GateDownAction", IE_Pressed, this, &ASkiJumper::GateDown);
	PlayerInputComponent->BindAxis("PitchAxis", this, &ASkiJumper::PitchInput);
}
void ASkiJumper::ActionPressed()
{
	if (CurrentState == EJumperState::OnGate)
	{
		// 1. Ruszenie z belki startowej!
		CurrentState = EJumperState::InRun;
		Velocity = FVector(300.0f, 0.0f, -150.0f);
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::White, TEXT("START Z BELKI!"));
	}
	else if (CurrentState == EJumperState::InRun && bIsGrounded)
	{
		// 2. Wybicie dzia³a TYLKO gdy narty dotykaj¹ rozbiegu/progu!
		CurrentState = EJumperState::InFlight;
		TakeoffLocation = GetActorLocation();
		CurrentPitchAngle = -15.0f;
		Velocity.Z = JumpForce;
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("WYBICIE!"));
	}
	else if (CurrentState == EJumperState::InFlight)
	{
		// 3. Przygotowanie telemarku przed l¹dowaniem
		CurrentPitchAngle = 0.0f;
		bTelemarkPrepared = true;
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