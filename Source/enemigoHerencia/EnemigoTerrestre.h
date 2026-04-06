#pragma once
#include "CoreMinimal.h"
#include "EnemigoPadre.h"
#include "EnemigoTerrestre.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AEnemigoTerrestre : public AEnemigoPadre
{
    GENERATED_BODY()
public:
    AEnemigoTerrestre();
    virtual void Mover(float DeltaTime) override;
};