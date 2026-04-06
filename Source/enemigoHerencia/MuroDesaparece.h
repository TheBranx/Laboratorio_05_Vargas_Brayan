#pragma once

#include "CoreMinimal.h"
#include "MuroPadre.h"
#include "MuroDesaparece.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AMuroDesaparece : public AMuroPadre
{
    GENERATED_BODY()

public:
    AMuroDesaparece();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Actuar(float DeltaTime) override;
};