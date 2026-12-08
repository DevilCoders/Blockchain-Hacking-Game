#pragma once
#include "CoreMinimal.h"

// Pixel-space layout shared by input and Canvas HUD.
// Keep action controls above the lower-screen virtual joysticks.
struct FGhostTouchLayout
{
    float W,H,S;
    FGhostTouchLayout(float Width,float Height):W(Width),H(Height),S(FMath::Min(Width/1280.f,Height/720.f)){}
    FBox2D Rect(float X,float Y,float Width,float Height) const {return FBox2D(FVector2D(X,Y),FVector2D(X+Width,Y+Height));}
    FBox2D Link() const { return Rect(W/2-110*S,145*S,220*S,64*S); }
    FBox2D Clear() const { return Rect(W/2+120*S,145*S,150*S,64*S); }
    FBox2D Node(int32 Index) const {return Rect(W/2-325*S+225*S*Index,H/2,200*S,70*S);}
};
