#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SkiHUD.generated.h"

UCLASS()
class MALYSZ1_API ASkiHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
