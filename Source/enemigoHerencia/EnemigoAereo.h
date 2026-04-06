#pragma once
#include "CoreMinimal.h"
#include "EnemigoPadre.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AEnemigoAereo : public AEnemigoPadre
{
    GENERATED_BODY()
public:
    AEnemigoAereo();
    virtual void Mover(float DeltaTime) override;
};