#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GhostGameMode.generated.h"

class UStaticMesh;
class UMaterialInterface;
UCLASS()
class HACKERS_API AGhostGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AGhostGameMode();
    virtual void StartPlay() override;
    virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;
private:
    UPROPERTY() TObjectPtr<UStaticMesh> Cube;
    UPROPERTY() TObjectPtr<UMaterialInterface> BasicMaterial;
    void Block(const FVector& Position,const FVector& Size,const FLinearColor& Color,bool bCollision=true);
    void Neon(const FVector& Position,const FColor& Color,float Strength,float Radius);
    void Sign(const FVector& Position,const FString& Text,const FColor& Color,float Size);
};
