#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputCoreTypes.h"
#include "GhostCharacter.generated.h"

class UCameraComponent;
UCLASS()
class HACKERS_API AGhostCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AGhostCharacter();
    virtual void BeginPlay() override;
    static bool UsesTouchHUD();
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    int32 GetMission() const { return Mission; }
    int32 GetCredits() const { return Credits; }
    int32 GetXP() const { return XP; }
    int32 GetStep() const { return Step; }
    int32 GetTrace() const { return Trace; }
    bool IsLinked() const { return bLinked; }
    bool IsNearTerminal() const;
    FString GetStatus() const { return Status; }
    static FVector TerminalPosition(int32 Index);
    static FString MissionName(int32 Index);
    static FString MissionClue(int32 Index);
    static constexpr int32 MissionCount = 3;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UCameraComponent> Camera;
    int32 Mission=0, Credits=0, XP=0, Step=0, Trace=0;
    bool bLinked=false;
    FString Status=TEXT("Find terminal 01. Stay in the simulation.");
    bool SaveOfflineProgress();
    void LoadOfflineProgress();
    void TurnRate(float Value);
    void LookRate(float Value);
    void TouchPressed(ETouchIndex::Type Finger, FVector Location);
    void Forward(float Value);
    void Right(float Value);
    void Interact();
    void NodeOne() { ChooseNode(1); }
    void NodeTwo() { ChooseNode(2); }
    void NodeThree() { ChooseNode(3); }
    void ChooseNode(int32 Node);
    void ResetPuzzle();
};
