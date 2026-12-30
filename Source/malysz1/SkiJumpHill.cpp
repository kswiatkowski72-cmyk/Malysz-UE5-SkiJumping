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
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BaseMatAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (BaseMatAsset.Succeeded())
	{
		BaseMaterial = BaseMatAsset.Object;
	}

	auto CreateSegment = [&](const TCHAR* Name, FVector Location, FRotator Rotation, FVector Scale) -> UStaticMeshComponent*
		{
			UStaticMeshComponent* MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(Name);
			MeshComp->SetupAttachment(RootComponent);
			if (CubeMeshAsset.Succeeded())
			{
				MeshComp->SetStaticMesh(CubeMeshAsset.Object);
			}
			MeshComp->SetRelativeLocation(Location);
			MeshComp->SetRelativeRotation(Rotation);
			MeshComp->SetRelativeScale3D(Scale);
			MeshComp->SetCollisionProfileName(TEXT("BlockAll"));
			return MeshComp;
		};

	InrunSlopeMesh = CreateSegment(TEXT("InrunSlope"), FVector(-3600.0f, 0.0f, 2400.0f), FRotator(-35.0f, 0.0f, 0.0f), FVector(80.0f, 6.0f, 1.0f));
	TakeoffTableMesh = CreateSegment(TEXT("TakeoffTable"), FVector(-550.0f, 0.0f, 110.0f), FRotator(-11.0f, 0.0f, 0.0f), FVector(12.0f, 6.0f, 1.0f));
	KnuckleMesh = CreateSegment(TEXT("Knuckle"), FVector(1200.0f, 0.0f, -900.0f), FRotator(-22.0f, 0.0f, 0.0f), FVector(30.0f, 25.0f, 1.0f));
	LandingSlopeMesh = CreateSegment(TEXT("LandingSlope"), FVector(8500.0f, 0.0f, -5800.0f), FRotator(-35.0f, 0.0f, 0.0f), FVector(160.0f, 35.0f, 1.0f));
	OutrunMesh = CreateSegment(TEXT("Outrun"), FVector(18500.0f, 0.0f, -10400.0f), FRotator(0.0f, 0.0f, 0.0f), FVector(80.0f, 40.0f, 1.0f));
	KPointLineMesh = CreateSegment(TEXT("KPointLine"), FVector(9800.0f, 0.0f, -6655.0f), FRotator(-35.0f, 0.0f, 0.0f), FVector(0.8f, 35.2f, 1.05f));
	HSLineMesh = CreateSegment(TEXT("HSLine"), FVector(11000.0f, 0.0f, -7495.0f), FRotator(-35.0f, 0.0f, 0.0f), FVector(0.8f, 35.2f, 1.05f));
}

void ASkiJumpHill::OnConstruction(const FTransform& Transform)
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
