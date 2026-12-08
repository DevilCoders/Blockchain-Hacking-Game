#include "GhostHUD.h"
#include "GhostCharacter.h"
#include "GhostTouchLayout.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

void AGhostHUD::DrawHUD()
{
    Super::DrawHUD();
    if(!Canvas || !GEngine || !GetOwningPlayerController()) return;
    const auto* Player=Cast<AGhostCharacter>(GetOwningPlayerController()->GetPawn());
    if(!Player) return;
    const float S=FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f);
    const float W=Canvas->SizeX, H=Canvas->SizeY;
    const bool bTouch=AGhostCharacter::UsesTouchHUD();
    const FGhostTouchLayout Layout(W,H);
    const FLinearColor Cyan(.15f,.95f,1.f), Red(1.f,.12f,.25f), White(.85f,.9f,.95f), Panel(.008f,.015f,.03f,.90f);
    auto Box=[&](float X,float Y,float Width,float Height,FLinearColor C) { DrawRect(C,X,Y,Width,Height); };
    auto Text=[&](const FString& T,float X,float Y,FLinearColor C,float Scale=1.f) { DrawText(T,C,X,Y,GEngine->GetSmallFont(),Scale*S,false); };
    Box(20*S,20*S,470*S,115*S,Panel);
    Box(20*S,20*S,470*S,3*S,Red);
    Text(TEXT("DEVILCODERS // HACKERS"),35*S,32*S,Red,1.8f);
    Text(AGhostCharacter::MissionName(Player->GetMission()),35*S,62*S,Cyan,1.45f);
    Text(FString::Printf(TEXT("XP %d    |    CREDITS %d    |    OFFLINE SIM"),Player->GetXP(),Player->GetCredits()),35*S,97*S,White,1.2f);
    Box(W-280*S,20*S,260*S,62*S,Panel);
    Text(FString::Printf(TEXT("OPERATIONS  %d / 3"),Player->GetMission()),W-265*S,35*S,Cyan,1.5f);
    for(int I=0;I<3;++I) Box(W-265*S+I*78*S,62*S,70*S,5*S,I<Player->GetMission()?Cyan:White*.25f);
    Box(W/2-2*S,H/2-2*S,4*S,4*S,Cyan);
    Box(20*S,H-88*S,W-40*S,68*S,Panel);
    Text(Player->GetStatus(),35*S,H-75*S,White,1.2f);
    Text(bTouch?TEXT("LEFT STICK MOVE   |   RIGHT STICK LOOK   |   TAP LINK / NODES"):TEXT("WASD MOVE   |   MOUSE LOOK   |   E LINK   |   1 2 3 ROUTE   |   R CLEAR"),35*S,H-48*S,Cyan,1.1f);
    if(Player->IsLinked())
    {
        float X=W*.5f-350*S,Y=H*.5f-135*S;
        Box(X,Y,700*S,270*S,Panel);
        Box(X,Y,700*S,3*S,Cyan);
        Text(TEXT("SECURE LINK // SIMULATED NETWORK"),X+20*S,Y+18*S,Cyan,1.65f);
        Text(AGhostCharacter::MissionClue(Player->GetMission()),X+20*S,Y+62*S,White,1.1f);
        Text(FString::Printf(TEXT("NODES VERIFIED: %d / 3    TRACE: %d / 3"),Player->GetStep(),Player->GetTrace()),X+20*S,Y+95*S,Red,1.2f);
        for(int I=0;I<3;++I)
        {
            float NX=X+(25+225*I)*S;
            Box(NX,Y+135*S,200*S,70*S,FLinearColor(.025f,.17f,.23f,.95f));
            Text(FString::Printf(TEXT("[ %d ] NODE"),I+1),NX+30*S,Y+155*S,Cyan,1.6f);
        }
        Text(bTouch?TEXT("Tap nodes in the correct order."):TEXT("Press number keys to route nodes. E disconnects."),X+20*S,Y+231*S,White,1.1f);
    }
    else if(Player->IsNearTerminal()) Text(bTouch?TEXT("TAP LINK"):TEXT("[E] ESTABLISH LINK"),W*.5f-100*S,H*.5f+25*S,Cyan,1.5f);
    if(bTouch && (Player->IsLinked() || Player->IsNearTerminal()))
    {
        auto TouchButton=[&](const FBox2D& R,const FString& Name)
        {
            Box(R.Min.X,R.Min.Y,R.Max.X-R.Min.X,R.Max.Y-R.Min.Y,Panel);
            Box(R.Min.X,R.Min.Y,R.Max.X-R.Min.X,3*S,Cyan);
            Text(Name,R.Min.X+12*S,R.Min.Y+20*S,Cyan,1.3f);
        };
        TouchButton(Layout.Link(),Player->IsLinked()?TEXT("DISCONNECT"):TEXT("ESTABLISH LINK"));
        if(Player->IsLinked()) TouchButton(Layout.Clear(),TEXT("CLEAR"));
    }
    if(Player->GetMission()<AGhostCharacter::MissionCount && !Player->IsLinked())
    {
        const FVector Delta=AGhostCharacter::TerminalPosition(Player->GetMission())-Player->GetActorLocation();
        const float Bearing=FMath::FindDeltaAngleDegrees(Player->GetActorRotation().Yaw,Delta.Rotation().Yaw);
        const TCHAR* Direction=FMath::Abs(Bearing)<25.f?TEXT("AHEAD"):Bearing>0.f?TEXT("RIGHT"):TEXT("LEFT");
        Text(FString::Printf(TEXT("ACTIVE TERMINAL // %.1f m // %s"),Delta.Size2D()/100.f,Direction),35*S,145*S,Cyan,1.2f);
    }
}
