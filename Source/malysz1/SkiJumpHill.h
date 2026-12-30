#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SkiJumpHill.generated.h"

UCLASS()
class MALYSZ1_API ASkiJumpHill : public AActor
{
	GENERATED_BODY()

public:
	ASkiJumpHill();

protected:
	virtual void OnConstruction(const FTransform& Transform) override;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	USceneComponent* RootScene;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* InrunSlopeMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* TakeoffTableMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* KnuckleMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* LandingSlopeMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* OutrunMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* KPointLineMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SkiHill")
	UStaticMeshComponent* HSLineMesh;

private:
	UPROPERTY()
	UMaterialInterface* BaseMaterial;
};
