#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SkiJumper.generated.h"

UENUM(BlueprintType)
enum class EJumperState : uint8
{
	InRun		UMETA(DisplayName = "Najazd"),
	InFlight	UMETA(DisplayName = "Lot"),
	Landed		UMETA(DisplayName = "Wyl¹dowany")
};

UCLASS()
class MALYSZ1_API ASkiJumper : public APawn
{
	GENERATED_BODY()

public:
	ASkiJumper();

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void ActionPressed();
	void PitchInput(float AxisValue);
	void RestartJump();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* JumperMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* HeadMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* LeftSkiMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* RightSkiMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float Gravity = 980.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float JumpForce = 650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float AerodynamicLift = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float PitchSensitivity = 75.0f;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	EJumperState CurrentState = EJumperState::InRun;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	FVector Velocity;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	float CurrentPitchAngle = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Scoring")
	FVector StartLocation;

	UPROPERTY(BlueprintReadOnly, Category = "Scoring")
	FVector TakeoffLocation;

	UPROPERTY(BlueprintReadOnly, Category = "Scoring")
	float JumpDistanceMeters = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	float CurrentWind = 0.0f;

private:
	UPROPERTY()
	UMaterialInterface* BaseMaterial;
};
