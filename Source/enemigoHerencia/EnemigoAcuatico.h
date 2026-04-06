#pragma once
#include "CoreMinimal.h"
#include "EnemigoPadre.h"
#include "EnemigoAcuatico.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AEnemigoAcuatico : public AEnemigoPadre
{
    GENERATED_BODY()
public:
    AEnemigoAcuatico();
    virtual void Mover(float DeltaTime) override;
};