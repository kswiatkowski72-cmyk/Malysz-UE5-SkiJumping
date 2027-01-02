#include "SkiJumpHill.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"

ASkiJumpHill::ASkiJumpHill()
{
	PrimaryActorTick.bCanEverTick = false;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BaseMatAsset(TEXT("/Game/M_Snieg.M_Snieg"));
	if (BaseMatAsset.Succeeded())
	{
		BaseMaterial = BaseMatAsset.Object;
	}

	auto CreateSegment = [&](const TCHAR* Name) -> UStaticMeshComponent*
		{
			UStaticMeshComponent* MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
			MeshComp->SetupAttachment(RootComponent);
			if (CubeMeshAsset.Succeeded())
			{
				MeshComp->SetStaticMesh(CubeMeshAsset.Object);
			}
			MeshComp->SetCollisionProfileName(TEXT("BlockAll"));
			return MeshComp;
		};

	InrunSlopeMesh = CreateSegment(TEXT("InrunSlope"));
	TakeoffTableMesh = CreateSegment(TEXT("TakeoffTable"));
	KnuckleMesh = CreateSegment(TEXT("Knuckle"));
	LandingSlopeMesh = CreateSegment(TEXT("LandingSlope"));
	OutrunMesh = CreateSegment(TEXT("Outrun"));
	KPointLineMesh = CreateSegment(TEXT("KPointLine"));
	HSLineMesh = CreateSegment(TEXT("HSLine"));

	SetHillSize(bIsMammothHill);
}

void ASkiJumpHill::SetHillSize(bool bMammoth)
{
	bIsMammothHill = bMammoth;

	if (!bMammoth)
	{
		// DU¯A SKOCZNIA (Zakopane K-120 / HS-134)
		InrunSlopeMesh->SetRelativeLocation(FVector(-3600.0f, 0.0f, 2400.0f));
		InrunSlopeMesh->SetRelativeRotation(FRotator(-35.0f, 0.0f, 0.0f));
		InrunSlopeMesh->SetRelativeScale3D(FVector(80.0f, 6.0f, 1.0f));

		TakeoffTableMesh->SetRelativeLocation(FVector(-550.0f, 0.0f, 110.0f));
		TakeoffTableMesh->SetRelativeRotation(FRotator(-11.0f, 0.0f, 0.0f));
		TakeoffTableMesh->SetRelativeScale3D(FVector(12.0f, 6.0f, 1.0f));

		KnuckleMesh->SetRelativeLocation(FVector(1200.0f, 0.0f, -900.0f));
		KnuckleMesh->SetRelativeRotation(FRotator(-22.0f, 0.0f, 0.0f));
		KnuckleMesh->SetRelativeScale3D(FVector(30.0f, 25.0f, 1.0f));

		LandingSlopeMesh->SetRelativeLocation(FVector(8500.0f, 0.0f, -5800.0f));
		LandingSlopeMesh->SetRelativeRotation(FRotator(-35.0f, 0.0f, 0.0f));
		LandingSlopeMesh->SetRelativeScale3D(FVector(160.0f, 35.0f, 1.0f));

		OutrunMesh->SetRelativeLocation(FVector(18500.0f, 0.0f, -10400.0f));
		OutrunMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
		OutrunMesh->SetRelativeScale3D(FVector(80.0f, 40.0f, 1.0f));

		KPointLineMesh->SetRelativeLocation(FVector(9800.0f, 0.0f, -6655.0f));
		KPointLineMesh->SetRelativeRotation(FRotator(-35.0f, 0.0f, 0.0f));
		KPointLineMesh->SetRelativeScale3D(FVector(0.8f, 35.2f, 1.05f));

		HSLineMesh->SetRelativeLocation(FVector(11000.0f, 0.0f, -7495.0f));
		HSLineMesh->SetRelativeRotation(FRotator(-35.0f, 0.0f, 0.0f));
		HSLineMesh->SetRelativeScale3D(FVector(0.8f, 35.2f, 1.05f));
	}
	else
	{
		// MAMUCIA SKOCZNIA (Planica K-200 / HS-240)
		InrunSlopeMesh->SetRelativeLocation(FVector(-5200.0f, 0.0f, 3520.0f));
		InrunSlopeMesh->SetRelativeRotation(FRotator(-35.0f, 0.0f, 0.0f));
		InrunSlopeMesh->SetRelativeScale3D(FVector(120.0f, 7.0f, 1.0f));

		TakeoffTableMesh->SetRelativeLocation(FVector(-650.0f, 0.0f, 130.0f));
		TakeoffTableMesh->SetRelativeRotation(FRotator(-11.0f, 0.0f, 0.0f));
		TakeoffTableMesh->SetRelativeScale3D(FVector(14.0f, 7.0f, 1.0f));

		KnuckleMesh->SetRelativeLocation(FVector(1800.0f, 0.0f, -1350.0f));
		KnuckleMesh->SetRelativeRotation(FRotator(-22.0f, 0.0f, 0.0f));
		KnuckleMesh->SetRelativeScale3D(FVector(45.0f, 35.0f, 1.0f));

		LandingSlopeMesh->SetRelativeLocation(FVector(14500.0f, 0.0f, -9900.0f));
		LandingSlopeMesh->SetRelativeRotation(FRotator(-36.0f, 0.0f, 0.0f));
		LandingSlopeMesh->SetRelativeScale3D(FVector(280.0f, 45.0f, 1.0f));

		OutrunMesh->SetRelativeLocation(FVector(30500.0f, 0.0f, -18100.0f));
		OutrunMesh->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
		OutrunMesh->SetRelativeScale3D(FVector(110.0f, 50.0f, 1.0f));

		KPointLineMesh->SetRelativeLocation(FVector(16300.0f, 0.0f, -11150.0f));
		KPointLineMesh->SetRelativeRotation(FRotator(-36.0f, 0.0f, 0.0f));
		KPointLineMesh->SetRelativeScale3D(FVector(1.0f, 45.2f, 1.05f));

		HSLineMesh->SetRelativeLocation(FVector(19600.0f, 0.0f, -13540.0f));
		HSLineMesh->SetRelativeRotation(FRotator(-36.0f, 0.0f, 0.0f));
		HSLineMesh->SetRelativeScale3D(FVector(1.0f, 45.2f, 1.05f));
	}
}

void ASkiJumpHill::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Odœwie¿enie rozmiaru skoczni od razu po klikniêciu ptaszka w edytorze
	SetHillSize(bIsMammothHill);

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

	FLinearColor SnowColor = FLinearColor(0.95f, 0.98f, 1.0f, 1.0f);
	FLinearColor InrunColor = FLinearColor(0.80f, 0.90f, 1.0f, 1.0f);
	FLinearColor RedLineColor = FLinearColor(0.9f, 0.05f, 0.05f, 1.0f);

	SetMeshColor(InrunSlopeMesh, InrunColor);
	SetMeshColor(TakeoffTableMesh, InrunColor);
	SetMeshColor(KnuckleMesh, SnowColor);
	SetMeshColor(LandingSlopeMesh, SnowColor);
	SetMeshColor(OutrunMesh, SnowColor);
	SetMeshColor(KPointLineMesh, RedLineColor);
	SetMeshColor(HSLineMesh, RedLineColor);
}

