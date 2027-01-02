#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SkiJumper.h"
#include "SkiSaveGame.generated.h"

UCLASS()
class MALYSZ1_API USkiSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basic")
	FString SavedPlayerName = TEXT("Ty (Malysz)");

	UPROPERTY(VisibleAnywhere, Category = "Basic")
	TArray<FJumpRecord> SavedLeaderboard;
};
