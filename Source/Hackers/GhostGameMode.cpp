#include "GhostGameMode.h"
#include "GhostCharacter.h"
#include "GhostHUD.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Engine/PointLight.h"
#include "Engine/TextRenderActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"

AGhostGameMode::AGhostGameMode()
{
    DefaultPawnClass=AGhostCharacter::StaticClass();
    HUDClass=AGhostHUD::StaticClass();
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    Cube=Mesh.Object; BasicMaterial=Mat.Object;
}
AActor* AGhostGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
    if(AActor* Existing=Super::ChoosePlayerStart_Implementation(Player)) return Existing;
    return GetWorld()->SpawnActor<APlayerStart>(FVector(-650,0,100),FRotator::ZeroRotator);
}
void AGhostGameMode::Block(const FVector& Position,const FVector& Size,const FLinearColor& Color,bool bCollision)
{
    if(!Cube) return;
    auto* Actor=GetWorld()->SpawnActor<AStaticMeshActor>(Position,FRotator::ZeroRotator);
    if(!Actor) return;
    auto* Mesh=Actor->GetStaticMeshComponent();
    Mesh->SetMobility(EComponentMobility::Movable);
    Mesh->SetStaticMesh(Cube);
    Actor->SetActorScale3D(Size/100.f);
    Mesh->SetCollisionProfileName(bCollision?FName(TEXT("BlockAll")):FName(TEXT("NoCollision")));
    if(BasicMaterial)
    {
        auto* MID=Mesh->CreateDynamicMaterialInstance(0,BasicMaterial);
        if(MID) MID->SetVectorParameterValue(TEXT("Color"),Color);
    }
}
void AGhostGameMode::Neon(const FVector& Position,const FColor& Color,float Strength,float Radius)
{
    if(auto* Light=GetWorld()->SpawnActor<APointLight>(Position,FRotator::ZeroRotator))
    {
        auto* Comp=Light->FindComponentByClass<UPointLightComponent>();
        if(!Comp) return;
        Comp->SetMobility(EComponentMobility::Movable);
        Comp->SetLightColor(FLinearColor(Color));
        Comp->SetIntensity(Strength);
        Comp->SetAttenuationRadius(Radius);
        Comp->SetCastShadows(false);
    }
}
void AGhostGameMode::Sign(const FVector& Position,const FString& Text,const FColor& Color,float Size)
{
    if(auto* Label=GetWorld()->SpawnActor<ATextRenderActor>(Position,FRotator(0,180,0)))
    {
        auto* Render=Label->GetTextRender();
        Render->SetText(FText::FromString(Text));
        Render->SetTextRenderColor(Color);
        Render->SetWorldSize(Size);
        Render->SetHorizontalAlignment(EHTA_Center);
    }
}
void AGhostGameMode::StartPlay()
{
    const FLinearColor Dark(.045f,.055f,.08f), Metal(.15f,.19f,.24f), Red(.85f,.015f,.04f), Cyan(.01f,.55f,.8f);
    Block(FVector(0,0,-25),FVector(2200,1500,50),Metal);
    Block(FVector(0,0,425),FVector(2200,1500,50),Dark);
    Block(FVector(-1100,0,200),FVector(50,1500,400),Dark);
    Block(FVector(1100,0,200),FVector(50,1500,400),Dark);
    Block(FVector(0,-750,200),FVector(2200,50,400),Dark);
    Block(FVector(0,750,200),FVector(2200,50,400),Dark);
    for(int32 I=0;I<8;++I)
    {
        float X=-900.f+I*250.f;
        Block(FVector(X,-715,200),FVector(24,22,360),Red,false);
        Block(FVector(X,715,200),FVector(24,22,360),Cyan,false);
        Block(FVector(X,0,3),FVector(4,1250,4),Metal,false);
        if(I%2==0) { Neon(FVector(X,-570,280),FColor(255,20,45),3500,650); Neon(FVector(X,570,280),FColor(0,190,255),3500,650); }
    }
    for(int32 I=0;I<3;++I)
    {
        FVector P=AGhostCharacter::TerminalPosition(I);
        Block(P+FVector(0,0,48),FVector(150,185,96),Metal);
        Block(P+FVector(35,0,124),FVector(18,158,62),Dark);
        Block(P+FVector(24,0,124),FVector(4,142,48),Cyan,false);
        Block(P+FVector(-33,0,102),FVector(65,118,10),Red,false);
        Sign(P+FVector(5,0,220),AGhostCharacter::MissionName(I),FColor::Cyan,21);
        Neon(P+FVector(-80,0,180),FColor(0,240,255),4500,420);
    }
    for(int32 I=0;I<4;++I)
    {
        float X=-450.f+I*180.f;
        Block(FVector(X,-560,130),FVector(125,110,260),Dark);
        for(int32 J=0;J<6;++J) Block(FVector(X,-500,45+J*35),FVector(95,5,8),Cyan,false);
    }
    Sign(FVector(1050,0,340),TEXT("H A C K E R S  //  DEVILCODERS"),FColor(255,45,75),39);
    Neon(FVector(-650,0,340),FColor(160,180,255),8000,950);
    Super::StartPlay();
}
