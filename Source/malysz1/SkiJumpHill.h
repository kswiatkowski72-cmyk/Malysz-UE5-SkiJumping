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

	UFUNCTION(BlueprintCallable, Category = "SkiHill")
	void SetHillSize(bool bMammoth);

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

	// Ptaszek w panelu Details: odznaczony = K-120 (Zakopane), zaznaczony = K-200 (Planica)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SkiHill")
	bool bIsMammothHill = false;

private:
	UPROPERTY()
	UMaterialInterface* BaseMaterial;
};

