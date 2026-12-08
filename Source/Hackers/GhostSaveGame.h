#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "GhostSaveGame.generated.h"

// Offline campaign only. Never trusted by the online economy.
UCLASS()
class HACKERS_API UGhostSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 Version=1;
    UPROPERTY(SaveGame) int32 CompletedMissions=0;
};
