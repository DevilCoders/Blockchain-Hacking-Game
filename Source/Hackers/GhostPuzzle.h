#pragma once
#include "CoreMinimal.h"

// Pure fictional node-routing rule; no system or network access.
struct FGhostPuzzle
{
    static bool IsCorrect(int32 Mission,int32 Step,int32 Node)
    {
        constexpr int32 Routes[3][3]={{2,1,3},{3,2,1},{1,3,2}};
        return Mission>=0 && Mission<3 && Step>=0 && Step<3 && Node>=1 && Node<=3 && Routes[Mission][Step]==Node;
    }
};
