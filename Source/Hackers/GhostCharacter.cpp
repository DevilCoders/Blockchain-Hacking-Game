#include "GhostCharacter.h"
#include "GhostSaveGame.h"
#include "GhostPuzzle.h"
#include "GhostTouchLayout.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
    const TCHAR* SaveSlot=TEXT("GhostOfflineCampaign_v1");
}

AGhostCharacter::AGhostCharacter()
{
    GetCapsuleComponent()->InitCapsuleSize(34.f,88.f);
    Camera=CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    Camera->SetupAttachment(GetCapsuleComponent());
    Camera->SetRelativeLocation(FVector(0,0,66));
    Camera->bUsePawnControlRotation=true;
    bUseControllerRotationYaw=true;
    GetCharacterMovement()->MaxWalkSpeed=420.f;
}
bool AGhostCharacter::UsesTouchHUD()
{
#if PLATFORM_ANDROID || PLATFORM_IOS
    return true;
#else
    return false;
#endif
}
void AGhostCharacter::BeginPlay()
{
    Super::BeginPlay();
    if(GetNetMode()==NM_Standalone) LoadOfflineProgress();
}
void AGhostCharacter::LoadOfflineProgress()
{
    if(!UGameplayStatics::DoesSaveGameExist(SaveSlot,0)) return;
    auto* Save=Cast<UGhostSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlot,0));
    if(!Save || Save->Version!=1 || Save->CompletedMissions<0 || Save->CompletedMissions>MissionCount)
    {
        Status=TEXT("Offline save invalid. Starting a new session.");
        return;
    }
    Mission=Save->CompletedMissions;
    Credits=Mission*100; XP=Mission*50;
    Status=Mission==MissionCount?TEXT("Campaign complete. Offline progress restored."):TEXT("Offline progress restored. Find the active terminal.");
}
bool AGhostCharacter::SaveOfflineProgress()
{
    if(GetNetMode()!=NM_Standalone) return false;
    auto* Save=Cast<UGhostSaveGame>(UGameplayStatics::CreateSaveGameObject(UGhostSaveGame::StaticClass()));
    if(!Save) return false;
    Save->CompletedMissions=Mission;
    return UGameplayStatics::SaveGameToSlot(Save,SaveSlot,0);
}
void AGhostCharacter::TurnRate(float Value)
{
    if(!bLinked) AddControllerYawInput(Value*100.f*GetWorld()->GetDeltaSeconds());
}
void AGhostCharacter::LookRate(float Value)
{
    if(!bLinked) AddControllerPitchInput(Value*85.f*GetWorld()->GetDeltaSeconds());
}
void AGhostCharacter::TouchPressed(ETouchIndex::Type Finger,FVector Location)
{
    if(!UsesTouchHUD()) return;
    auto* PC=Cast<APlayerController>(GetController());
    if(!PC) return;
    int32 W=0,H=0; PC->GetViewportSize(W,H);
    if(W<=0 || H<=0) return;
    const FGhostTouchLayout Layout(W,H);
    const FVector2D P(Location.X,Location.Y);
    if(Layout.Link().IsInside(P)) { Interact(); return; }
    if(!bLinked) return;
    if(Layout.Clear().IsInside(P)) { ResetPuzzle(); return; }
    for(int32 I=0;I<3;++I) if(Layout.Node(I).IsInside(P)) { ChooseNode(I+1); return; }
}
void AGhostCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("MoveForward",this,&AGhostCharacter::Forward);
    Input->BindAxis("MoveRight",this,&AGhostCharacter::Right);
    Input->BindAxis("Turn",this,&AGhostCharacter::AddControllerYawInput);
    Input->BindAxis("LookUp",this,&AGhostCharacter::AddControllerPitchInput);
    Input->BindAxis("TurnRate",this,&AGhostCharacter::TurnRate);
    Input->BindAxis("LookRate",this,&AGhostCharacter::LookRate);
    Input->BindTouch(IE_Pressed,this,&AGhostCharacter::TouchPressed);
    Input->BindAction("Interact",IE_Pressed,this,&AGhostCharacter::Interact);
    Input->BindAction("NodeOne",IE_Pressed,this,&AGhostCharacter::NodeOne);
    Input->BindAction("NodeTwo",IE_Pressed,this,&AGhostCharacter::NodeTwo);
    Input->BindAction("NodeThree",IE_Pressed,this,&AGhostCharacter::NodeThree);
    Input->BindAction("ResetPuzzle",IE_Pressed,this,&AGhostCharacter::ResetPuzzle);
}
void AGhostCharacter::Forward(float Value) { if(!bLinked) AddMovementInput(GetActorForwardVector(),Value); }
void AGhostCharacter::Right(float Value) { if(!bLinked) AddMovementInput(GetActorRightVector(),Value); }
FVector AGhostCharacter::TerminalPosition(int32 Index) { return FVector(850.f,-400.f+400.f*Index,0.f); }
FString AGhostCharacter::MissionName(int32 Index)
{
    const TCHAR* Names[]={TEXT("01 // SIGNAL BREACH"),TEXT("02 // NEON VAULT"),TEXT("03 // GHOST PROTOCOL")};
    return Index>=0 && Index<MissionCount ? FString(Names[Index]) : FString(TEXT("OPERATION COMPLETE"));
}
FString AGhostCharacter::MissionClue(int32 Index)
{
    const TCHAR* Clues[]={TEXT("Relay before origin. Archive last. [1 Origin | 2 Relay | 3 Archive]"),
      TEXT("Shield first, then relay, then origin. [1 Origin | 2 Relay | 3 Shield]"),
      TEXT("Wake origin. Seal vault. Restore relay. [1 Origin | 2 Relay | 3 Vault]")};
    return Index>=0 && Index<MissionCount ? FString(Clues[Index]) : FString(TEXT("All systems restored."));
}
bool AGhostCharacter::IsNearTerminal() const
{
    return Mission<MissionCount && FVector::Dist2D(GetActorLocation(),TerminalPosition(Mission))<230.f;
}
void AGhostCharacter::Interact()
{
    if(bLinked) { bLinked=false; Step=Trace=0; Status=TEXT("Disconnected. Attempt reset."); return; }
    if(!IsNearTerminal()) { Status=TEXT("Move closer to the active terminal."); return; }
    bLinked=true; Step=Trace=0; Status=TEXT("LINK ESTABLISHED // Route the three fictional nodes.");
}
void AGhostCharacter::ChooseNode(int32 Node)
{
    if(!bLinked || !IsNearTerminal() || Mission>=MissionCount) return;
    if(!FGhostPuzzle::IsCorrect(Mission,Step,Node))
    {
        Step=0; ++Trace;
        Status=TEXT("ROUTE REJECTED // Sequence reset.");
        if(Trace>=3) { bLinked=false; Trace=0; Status=TEXT("TRACE MAX // Reconnect with E."); }
        return;
    }
    ++Step;
    Status=TEXT("NODE VERIFIED");
    if(Step==3)
    {
        Credits+=100; XP+=50; ++Mission; Step=Trace=0; bLinked=false;
        Status=Mission==MissionCount ? TEXT("GHOST PROTOCOL COMPLETE // 300 credits, 150 XP.") : TEXT("MISSION COMPLETE // +100 credits / +50 XP. Find next terminal.");
        if(!SaveOfflineProgress()) Status+=TEXT(" // Offline save unavailable.");
    }
}
void AGhostCharacter::ResetPuzzle()
{
    if(bLinked) { Step=0; Status=TEXT("Route cleared. Trace remains."); }
}
