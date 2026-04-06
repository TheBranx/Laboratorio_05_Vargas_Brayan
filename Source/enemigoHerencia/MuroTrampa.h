#pragma once

#include "CoreMinimal.h"
#include "MuroPadre.h"
#include "MuroTrampa.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AMuroTrampa : public AMuroPadre
{
    GENERATED_BODY()

public:
    AMuroTrampa();

protected:
    virtual void BeginPlay() override;

    // Variable para evitar divisiones infinitas
    bool bYaSeDividio;

public:
    virtual void Actuar(float DeltaTime) override;
};