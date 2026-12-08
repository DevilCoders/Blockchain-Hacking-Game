#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GhostHUD.generated.h"

UCLASS()
class HACKERS_API AGhostHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
