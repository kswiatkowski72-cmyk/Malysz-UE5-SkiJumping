#include "SkiJumper.h"
#include "SkiSaveGame.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "SkiJumpHill.h"
#include "GameFramework/PlayerController.h"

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

	StartGateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StartGateMesh"));
	StartGateMesh->SetupAttachment(RootComponent);
	if (CubeAsset.Succeeded()) StartGateMesh->SetStaticMesh(CubeAsset.Object);
	StartGateMesh->SetRelativeScale3D(FVector(0.3f, 2.5f, 0.25f));
	StartGateMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	TrafficLightMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrafficLightMesh"));
	TrafficLightMesh->SetupAttachment(RootComponent);
	if (SphereAsset.Succeeded()) TrafficLightMesh->SetStaticMesh(SphereAsset.Object);
	TrafficLightMesh->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.8f));
	TrafficLightMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ASkiJumper::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (!BaseMaterial) return;

	auto SetMeshColor = [&](UStaticMeshComponent* Mesh, FLinearColor Color) -> UMaterialInstanceDynamic*
		{
			if (Mesh)
			{
				UMaterialInstanceDynamic* DynMat = Mesh->CreateDynamicMaterialInstance(0, BaseMaterial);
				if (DynMat)
				{
					DynMat->SetVectorParameterValue(TEXT("Color"), Color);
					return DynMat;
				}
			}
			return nullptr;
		};

	SetMeshColor(JumperMesh, FLinearColor(0.85f, 0.05f, 0.05f, 1.0f));
	SetMeshColor(HeadMesh, FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));
	SetMeshColor(LeftSkiMesh, FLinearColor(1.0f, 0.8f, 0.05f, 1.0f));
	SetMeshColor(RightSkiMesh, FLinearColor(1.0f, 0.8f, 0.05f, 1.0f));
	SetMeshColor(StartGateMesh, FLinearColor(1.0f, 0.4f, 0.0f, 1.0f));
	TrafficLightMat = SetMeshColor(TrafficLightMesh, FLinearColor(0.0f, 1.0f, 0.0f, 1.0f));
}

void ASkiJumper::SaveRecordsToDisk()
{
	FString SlotName = bCurrentHillIsMammoth ? TEXT("PlanicaRecordsSlot") : TEXT("ZakopaneRecordsSlot");
	USkiSaveGame* SaveGameInstance = Cast<USkiSaveGame>(UGameplayStatics::CreateSaveGameObject(USkiSaveGame::StaticClass()));
	if (SaveGameInstance)
	{
		SaveGameInstance->SavedLeaderboard = Leaderboard;
		UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, 0);
	}
}

void ASkiJumper::LoadRecordsFromDisk()


//void ASkiJumper::LoadRecordsFromDisk()
{
	// 1. Wczytujemy imiê gracza z dedykowanego slotu profilu
	if (UGameplayStatics::DoesSaveGameExist(TEXT("PlayerProfileSlot"), 0))
	{
		USkiSaveGame* ProfileGame = Cast<USkiSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("PlayerProfileSlot"), 0));
		if (ProfileGame && !ProfileGame->SavedPlayerName.IsEmpty())
		{
			CurrentPlayerName = ProfileGame->SavedPlayerName;
		}
	}

	// 2. Wczytujemy tabelê wyników dla aktualnej skoczni
	FString SlotName = bCurrentHillIsMammoth ? TEXT("PlanicaRecordsSlot") : TEXT("ZakopaneRecordsSlot");
	if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		USkiSaveGame* LoadedGame = Cast<USkiSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		if (LoadedGame && LoadedGame->SavedLeaderboard.Num() > 0)
		{
			Leaderboard = LoadedGame->SavedLeaderboard;
			return;
		}
	}

	Leaderboard.Empty();
	if (bCurrentHillIsMammoth)
	{
		Leaderboard.Add({ TEXT("R. Kranjec"), 232.0f, 438.5f });
		Leaderboard.Add({ TEXT("P. Prevc"), 228.5f, 429.0f });
		Leaderboard.Add({ TEXT("S. Kraft"), 224.0f, 418.2f });
		Leaderboard.Add({ TEXT("K. Stoch"), 219.5f, 409.6f });
	}
	else
	{
		Leaderboard.Add({ TEXT("S. Hannawald"), 132.5f, 268.4f });
		Leaderboard.Add({ TEXT("J. Ahonen"), 129.0f, 259.2f });
		Leaderboard.Add({ TEXT("M. Schmitt"), 125.5f, 248.6f });
		Leaderboard.Add({ TEXT("K. Stoch"), 123.0f, 241.0f });
	}
}


void ASkiJumper::BeginPlay()
{
	Super::BeginPlay();

	ASkiJumpHill* FoundHill = Cast<ASkiJumpHill>(UGameplayStatics::GetActorOfClass(GetWorld(), ASkiJumpHill::StaticClass()));
	if (FoundHill && FoundHill->InrunSlopeMesh)
	{
		bCurrentHillIsMammoth = FoundHill->bIsMammothHill;
		FVector InrunCenter = FoundHill->InrunSlopeMesh->GetComponentLocation();

		if (bCurrentHillIsMammoth)
		{
			TopGateLocation = InrunCenter + FVector(-4350.0f, 0.0f, 3220.0f);
			//TopGateLocation = InrunCenter + FVector(-4600.0f, 0.0f, 3400.0f);
		}
		else
		{
			TopGateLocation = InrunCenter + FVector(-3100.0f, 0.0f, 2350.0f);
		}
	}
	else
	{
		TopGateLocation = FVector(-6700.0f, 0.0f, 4800.0f);
	}

	if (StartGateMesh) StartGateMesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	if (TrafficLightMesh) TrafficLightMesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	// Wymuszenie przejêcia myszki i klawiatury w samodzielnym pliku .exe (Shipping)
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;
	}

	LoadRecordsFromDisk();
	RestartJump();
}

void ASkiJumper::UpdateGatePosition()
{
	int32 StepsDown = 15 - CurrentGate;
	float SlopeAngleRad = FMath::DegreesToRadians(35.0f);
	float StepDistance = bCurrentHillIsMammoth ? 210.0f : 160.0f;

	FVector TargetPos;
	TargetPos.X = TopGateLocation.X + (StepsDown * StepDistance * FMath::Cos(SlopeAngleRad));
	TargetPos.Y = TopGateLocation.Y;
	TargetPos.Z = TopGateLocation.Z - (StepsDown * StepDistance * FMath::Sin(SlopeAngleRad));

	SetActorLocation(TargetPos);

	if (StartGateMesh)
	{
		StartGateMesh->SetWorldLocation(TargetPos + FVector(-20.0f, 0.0f, -15.0f));
		StartGateMesh->SetWorldRotation(FRotator(-35.0f, 0.0f, 0.0f));
	}
	if (TrafficLightMesh)
	{
		TrafficLightMesh->SetWorldScale3D(FVector(0.6f, 0.6f, 0.6f));
		TrafficLightMesh->SetWorldLocation(TargetPos + FVector(120.0f, -220.0f, 40.0f));
	}
}

void ASkiJumper::UpdateWindAndLight()
{
	WindTop = FMath::Clamp(WindTop + FMath::FRandRange(-0.8f, 0.8f), -3.5f, 4.0f);
	WindMid = FMath::Clamp(WindMid + FMath::FRandRange(-0.9f, 0.9f), -3.5f, 4.0f);
	WindBottom = FMath::Clamp(WindBottom + FMath::FRandRange(-1.0f, 1.0f), -3.5f, 4.0f);

	float AverageWind = (WindTop + WindMid + WindBottom) / 3.0f;
	bGreenLight = (AverageWind >= -2.2f && AverageWind <= 2.8f);

	if (TrafficLightMat)
	{
		FLinearColor LightColor = bGreenLight ? FLinearColor(0.0f, 1.0f, 0.0f, 1.0f) : FLinearColor(1.0f, 0.0f, 0.0f, 1.0f);
		TrafficLightMat->SetVectorParameterValue(TEXT("Color"), LightColor);
	}
}

void ASkiJumper::GateUp()
{
	if (CurrentState == EJumperState::OnGate && CurrentGate < 15 && !bIsDemoMode)
	{
		CurrentGate++;
		UpdateGatePosition();
	}
}

void ASkiJumper::GateDown()
{
	if (CurrentState == EJumperState::OnGate && CurrentGate > 1 && !bIsDemoMode)
	{
		CurrentGate--;
		UpdateGatePosition();
	}
}

void ASkiJumper::ToggleDemoMode()
{
	bIsDemoMode = !bIsDemoMode;
	DemoReactionTimer = 1.5f;
	if (GEngine)
	{
		FString Msg = bIsDemoMode ? TEXT("WLACZONO TRYB DEMO (Komputer skacze sam - nacisnij D aby przejac kontrole)") : TEXT("WYLACZONO TRYB DEMO (Sterowanie reczne)");
		GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Magenta, Msg);
	}
	if (bIsDemoMode && CurrentState == EJumperState::Landed)
	{
		RestartJump();
	}
}
void ASkiJumper::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("MainMenu")));
}

void ASkiJumper::RestartJump()
{
	CurrentState = EJumperState::OnGate;
	Velocity = FVector::ZeroVector;
	CurrentPitchAngle = -35.0f;
	JumpDistanceMeters = 0.0f;
	bTelemarkPrepared = false;
	bIsGrounded = false;
	DemoReactionTimer = 1.5f;

	SetActorRotation(FRotator(-35.0f, 0.0f, 0.0f));
	if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
	if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);

	UpdateGatePosition();

	WindTop = FMath::FRandRange(-2.5f, 3.0f);
	WindMid = FMath::FRandRange(-2.5f, 3.0f);
	WindBottom = FMath::FRandRange(-2.5f, 3.0f);
	UpdateWindAndLight();
}

void ASkiJumper::ShowLeaderboard()
{
	if (!GEngine) return;

	FString HillTitle = bCurrentHillIsMammoth ? TEXT("=== PLANICA K-200 - KLASYFIKACJA (TOP 5) ===") : TEXT("=== ZAKOPANE K-120 - KLASYFIKACJA (TOP 5) ===");
	GEngine->AddOnScreenDebugMessage(10, 12.0f, FColor::Orange, HillTitle);

	int32 MaxRows = FMath::Min(5, Leaderboard.Num());
	for (int32 i = 0; i < MaxRows; i++)
	{
		FString RowText = FString::Printf(TEXT("%d. %s - Najdluzszy: %.1f m | Suma: %.1f pkt"),
			i + 1, *Leaderboard[i].PlayerName, Leaderboard[i].Distance, Leaderboard[i].TotalPoints);
		FColor RowColor = (Leaderboard[i].PlayerName.Contains(TEXT("Ty")) || Leaderboard[i].PlayerName.Contains(TEXT("DEMO"))) ? FColor::Green : FColor::White;
		GEngine->AddOnScreenDebugMessage(11 + i, 12.0f, RowColor, RowText);
	}
}
void ASkiJumper::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (CurrentState == EJumperState::OnGate)
	{
		WindTimer += DeltaTime;
		if (WindTimer >= 1.2f)
		{
			WindTimer = 0.0f;
			UpdateWindAndLight();
		}
		if (bIsDemoMode && bGreenLight)
		{
			DemoReactionTimer -= DeltaTime;
			if (DemoReactionTimer <= 0.0f)
			{
				ActionPressed();
			}
		}
		if (GEngine)
		{
			FString LightStatus = bGreenLight ? TEXT("[ZIELONE]") : TEXT("[CZERWONE - CZEKAJ]");
			FColor StatusColor = bGreenLight ? FColor::Green : FColor::Red;
			FString ModePrefix = bIsDemoMode ? TEXT("[DEMO] ") : TEXT("");
			FString HillName = bCurrentHillIsMammoth ? TEXT("PLANICA K-200") : TEXT("ZAKOPANE K-120");
			GEngine->AddOnScreenDebugMessage(1, 0.0f, StatusColor,
				FString::Printf(TEXT("%s[%s] SERIA %d/2 | %s | Belka: %d/15 | Wiatr: %.1f / %.1f / %.1f m/s | D = Demo"),
					*ModePrefix, *HillName, CurrentRound, *LightStatus, CurrentGate, WindTop, WindMid, WindBottom));
		}
		return;
	}
	if (CurrentState == EJumperState::InRun)
	{
		float MaxRunSpeed = bCurrentHillIsMammoth ? 2800.0f : 2250.0f;
		if (Velocity.X < MaxRunSpeed)
		{
			Velocity.X += 480.0f * DeltaTime;
		}
		Velocity.Z = -1800.0f;
		if (bIsDemoMode && bIsGrounded)
		{
			FHitResult EdgeCheck;
			FVector LookAheadStart = GetActorLocation() + FVector(120.0f, 0.0f, 100.0f);
			FVector LookAheadEnd = LookAheadStart - FVector(0.0f, 0.0f, 300.0f);
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			if (!GetWorld()->LineTraceSingleByChannel(EdgeCheck, LookAheadStart, LookAheadEnd, ECC_WorldStatic, Params))
			{
				// W trybie DEMO wywo³ujemy bezpoœrednio logikê wybicia
				CurrentState = EJumperState::InFlight;
				TakeoffLocation = GetActorLocation();
				CurrentPitchAngle = -15.0f;
				Velocity.Z = JumpForce;
				if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("WYBICIE (DEMO)!"));
			}
		}
		float SpeedKmh = (Velocity.Size() / 100.0f) * 3.6f;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::White,
				FString::Printf(TEXT("Seria %d/2 | Belka: %d | Predkosc: %.1f km/h | SPACJA = WYBICIE"), CurrentRound, CurrentGate, SpeedKmh));
		}
	}
	else if (CurrentState == EJumperState::InFlight)
	{
		float DistanceCm = FVector::Dist(TakeoffLocation, GetActorLocation());
		JumpDistanceMeters = DistanceCm / 100.0f;
		float ActiveWind = WindTop;
		if (JumpDistanceMeters > 80.0f) ActiveWind = WindBottom;
		else if (JumpDistanceMeters > 35.0f) ActiveWind = WindMid;
		if (bIsDemoMode)
		{
			FHitResult GroundDistHit;
			FVector DownStart = GetActorLocation();
			FVector DownEnd = DownStart - FVector(0.0f, 0.0f, 350.0f);
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			if (GetWorld()->LineTraceSingleByChannel(GroundDistHit, DownStart, DownEnd, ECC_WorldStatic, Params) && JumpDistanceMeters > 20.0f)
			{
				if (!bTelemarkPrepared)
				{
					CurrentPitchAngle = -5.0f;
					bTelemarkPrepared = true;
				}
			}
			else
			{
				CurrentPitchAngle = FMath::FInterpTo(CurrentPitchAngle, -18.0f, DeltaTime, 4.0f);
			}
		}
		float OptimalAngle = -18.0f;
		float AngleDifference = FMath::Abs(CurrentPitchAngle - OptimalAngle);
		float LiftMultiplier = FMath::Clamp(1.0f - (AngleDifference / 45.0f), 0.1f, 1.0f);
		float WindBonus = ActiveWind * 35.0f;
		float LiftForce = (Velocity.X * 0.21f * LiftMultiplier) + WindBonus;
		Velocity.Z += (LiftForce - Gravity * 0.90f) * DeltaTime;
		Velocity.X -= (165.0f * (1.0f - LiftMultiplier * 0.4f)) * DeltaTime;
		FRotator NewRotation = FRotator(CurrentPitchAngle - 45.0f, 0.0f, 0.0f);
		SetActorRotation(NewRotation);
		if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator(35.0f, -16.0f, 0.0f));
		if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator(35.0f, 16.0f, 0.0f));
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Cyan,
				FString::Printf(TEXT("Seria %d/2 | Kat: %.1f | Odleglosc: %.1f m | Wiatr: %.1f m/s"), CurrentRound, CurrentPitchAngle, JumpDistanceMeters, ActiveWind));
		}
	}
	else if (CurrentState == EJumperState::Landed && bIsDemoMode)
	{
		DemoReactionTimer -= DeltaTime;
		if (DemoReactionTimer <= 0.0f)
		{
			RestartJump();
		}
	}
	FHitResult Hit;
	AddActorWorldOffset(Velocity * DeltaTime, true, &Hit);
	if (Hit.bBlockingHit)
	{
		bIsGrounded = true;
		if (CurrentState == EJumperState::InRun)
		{
			FVector SlideVector = FVector::VectorPlaneProject(Velocity * DeltaTime, Hit.Normal);
			SlideVector.Z = FMath::Min(SlideVector.Z, 0.0f);
			AddActorWorldOffset(SlideVector, true);
			Velocity.Z = -150.0f;
			float SurfacePitch = Hit.Normal.Rotation().Pitch - 90.0f;
			SetActorRotation(FRotator(SurfacePitch, 0.0f, 0.0f));
		}
		else if (CurrentState == EJumperState::InFlight)
		{
			CurrentState = EJumperState::Landed;
			Velocity = FVector::ZeroVector;
			DemoReactionTimer = 3.5f;
			SetActorRotation(FRotator(-35.0f, 0.0f, 0.0f));
			if (LeftSkiMesh) LeftSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
			if (RightSkiMesh) RightSkiMesh->SetRelativeRotation(FRotator::ZeroRotator);
			float KPoint = bCurrentHillIsMammoth ? 200.0f : 120.0f;
			float BasePoints = bCurrentHillIsMammoth ? 120.0f : 60.0f;
			float MeterValue = bCurrentHillIsMammoth ? 1.2f : 1.8f;
			float GateBonus = (15 - CurrentGate) * 1.5f;
			float StylePoints = bTelemarkPrepared ? 55.5f : 48.0f;
			float JumpPoints = FMath::Max(0.0f, BasePoints + ((JumpDistanceMeters - KPoint) * MeterValue) + StylePoints + GateBonus);
			FString LandingType = bTelemarkPrepared ? TEXT("TELEMARK!") : TEXT("Na dwie nogi");
			if (CurrentRound == 1)
			{
				Round1Distance = JumpDistanceMeters;
				Round1Points = JumpPoints;
				CurrentRound = 2;
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow,
						FString::Printf(TEXT("1. SERIA (%s): %.1f m (%.1f pkt) | Wcisnij R aby przejsc do 2. SERII!"),
							*LandingType, JumpDistanceMeters, JumpPoints));
				}
			}
			else
			{
				float TotalCompetitionPoints = Round1Points + JumpPoints;
				float BestDistance = FMath::Max(Round1Distance, JumpDistanceMeters);
				//FString JumperName = bIsDemoMode ? TEXT("CPU (DEMO)") : TEXT("Ty (Malysz)");
				FString JumperName = bIsDemoMode ? TEXT("CPU (DEMO)") : CurrentPlayerName;
				Leaderboard.Add({ JumperName, BestDistance, TotalCompetitionPoints });
				Leaderboard.Sort([](const FJumpRecord& A, const FJumpRecord& B) {
					return A.TotalPoints > B.TotalPoints;
					});
				SaveRecordsToDisk();
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Green,
						FString::Printf(TEXT("KONIEC KONKURSU (%s): 2. skok %.1f m | SUMA: %.1f pkt! (Zapisano | R = Nowy konkurs)"),
							*LandingType, JumpDistanceMeters, TotalCompetitionPoints));
				}
				CurrentRound = 1;
				Round1Distance = 0.0f;
				Round1Points = 0.0f;
			}
			ShowLeaderboard();
		}
	}
	else
	{
		bIsGrounded = false;
		if (CurrentState == EJumperState::InRun)
		{
			FHitResult FloorCheck;
			FVector StartCheck = GetActorLocation();
			FVector EndCheck = StartCheck - FVector(0.0f, 0.0f, 150.0f);
			FCollisionQueryParams Params;
			Params.AddIgnoredActor(this);
			if (!GetWorld()->LineTraceSingleByChannel(FloorCheck, StartCheck, EndCheck, ECC_WorldStatic, Params))
			{
				CurrentState = EJumperState::InFlight;
				TakeoffLocation = GetActorLocation();
				CurrentPitchAngle = -10.0f;
				if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("SPOZNIONE WYBICIE!"));
			}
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
	PlayerInputComponent->BindAction("DemoAction", IE_Pressed, this, &ASkiJumper::ToggleDemoMode);
	PlayerInputComponent->BindAxis("PitchAxis", this, &ASkiJumper::PitchInput);
	PlayerInputComponent->BindAction("MainMenuAction", IE_Pressed, this, &ASkiJumper::ReturnToMainMenu);

}
void ASkiJumper::ActionPressed()
{
	if (bIsDemoMode && CurrentState != EJumperState::OnGate)
	{
		return;
	}
	if (CurrentState == EJumperState::OnGate)
	{
		if (!bGreenLight)
		{
			if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("CZERWONE SWIATLO! Zbyt silny wiatr - poczekaj na zielone!"));
			return;
		}
		CurrentState = EJumperState::InRun;
		Velocity = FVector(300.0f, 0.0f, -150.0f);
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::White, TEXT("START Z BELKI!"));
	}
	else if (CurrentState == EJumperState::InRun && bIsGrounded)
	{
		CurrentState = EJumperState::InFlight;
		TakeoffLocation = GetActorLocation();
		CurrentPitchAngle = -15.0f;
		Velocity.Z = JumpForce;
		if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("WYBICIE!"));
	}
	else if (CurrentState == EJumperState::InFlight)
	{
		CurrentPitchAngle = -5.0f;
		bTelemarkPrepared = true;
	}
}
void ASkiJumper::PitchInput(float AxisValue)
{
	if (CurrentState == EJumperState::InFlight && AxisValue != 0.0f && !bIsDemoMode)
	{
		CurrentPitchAngle += AxisValue * PitchSensitivity * GetWorld()->GetDeltaSeconds();
		CurrentPitchAngle = FMath::Clamp(CurrentPitchAngle, -60.0f, 45.0f);
	}
}