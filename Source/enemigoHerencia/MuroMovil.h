#pragma once

#include "CoreMinimal.h"
#include "MuroPadre.h"
#include "MuroMovil.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AMuroMovil : public AMuroPadre
{
    GENERATED_BODY()

public:
    AMuroMovil();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Actuar(float DeltaTime) override;
};