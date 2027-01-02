#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SkiJumper.generated.h"

UENUM(BlueprintType)
enum class EJumperState : uint8
{
	OnGate		UMETA(DisplayName = "Na belce"),
	InRun		UMETA(DisplayName = "Najazd"),
	InFlight	UMETA(DisplayName = "Lot"),
	Landed		UMETA(DisplayName = "Wyl¹dowany")
};

USTRUCT(BlueprintType)
struct FJumpRecord
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString PlayerName;

	UPROPERTY(BlueprintReadOnly)
	float Distance = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float TotalPoints = 0.0f;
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
	void ShowLeaderboard();
	void GateUp();
	void GateDown();
	void UpdateGatePosition();
	void ToggleDemoMode();
	void SwitchHill();
	void ReturnToMainMenu();
	void SaveRecordsToDisk();
	void LoadRecordsFromDisk();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* JumperMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* HeadMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* LeftSkiMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* RightSkiMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* StartGateMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* TrafficLightMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float Gravity = 980.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float JumpForce = 330.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Physics")
	float PitchSensitivity = 75.0f;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	EJumperState CurrentState = EJumperState::OnGate;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	FVector Velocity;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	float CurrentPitchAngle = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gate")
	FVector TopGateLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gate")
	int32 CurrentGate = 10;

	UPROPERTY(BlueprintReadOnly, Category = "Scoring")
	FVector TakeoffLocation;

	UPROPERTY(BlueprintReadOnly, Category = "Scoring")
	float JumpDistanceMeters = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	float WindTop = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	float WindMid = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Physics")
	float WindBottom = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Gate")
	bool bGreenLight = true;

	UPROPERTY(BlueprintReadOnly, Category = "Demo")
	bool bIsDemoMode = false;

	UPROPERTY(BlueprintReadOnly, Category = "WorldCup")
	int32 CurrentRound = 1;

	UPROPERTY(BlueprintReadOnly, Category = "WorldCup")
	float Round1Distance = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "WorldCup")
	float Round1Points = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scoring")
	FString CurrentPlayerName = TEXT("Ty (Malysz)");

	UPROPERTY(BlueprintReadOnly, Category = "Scoring")
	
	TArray<FJumpRecord> Leaderboard;

	bool bTelemarkPrepared = false;
	bool bIsGrounded = false;
	bool bCurrentHillIsMammoth = false;

private:
	UPROPERTY()
	UMaterialInterface* BaseMaterial;

	UPROPERTY()
	UMaterialInstanceDynamic* TrafficLightMat;

	float WindTimer = 0.0f;
	float DemoReactionTimer = 0.0f;
	void UpdateWindAndLight();
};

