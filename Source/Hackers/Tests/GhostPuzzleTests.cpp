#include "../GhostPuzzle.h"
#include "../GhostTouchLayout.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGhostRoutesTest,"Hackers.Gameplay.Routes",EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::EngineFilter)
bool FGhostRoutesTest::RunTest(const FString& Parameters)
{
    const int32 Expected[3][3]={{2,1,3},{3,2,1},{1,3,2}};
    for(int32 M=0;M<3;++M) for(int32 S=0;S<3;++S) for(int32 N=1;N<=3;++N)
        TestEqual(TEXT("Exactly one correct node per step"),FGhostPuzzle::IsCorrect(M,S,N),N==Expected[M][S]);
    TestFalse(TEXT("Invalid mission"),FGhostPuzzle::IsCorrect(3,0,1));
    TestFalse(TEXT("Invalid step"),FGhostPuzzle::IsCorrect(0,3,1));
    TestFalse(TEXT("Invalid node"),FGhostPuzzle::IsCorrect(0,0,0));
    const FGhostTouchLayout L(1280,720);
    TestTrue(TEXT("Node center is hittable"),L.Node(1).IsInside(FVector2D(640,395)));
    TestFalse(TEXT("Different node is not hit"),L.Node(0).IsInside(FVector2D(640,395)));
    return true;
}
#endif
