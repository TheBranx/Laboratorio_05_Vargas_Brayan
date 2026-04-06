#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemigoPadre.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AEnemigoPadre : public AActor
{
    GENERATED_BODY()

public:
    AEnemigoPadre();

protected: // <-- REGLA DE ORO: Encapsulamiento activado
    UPROPERTY(VisibleAnywhere, Category = "Componentes")
    class UStaticMeshComponent* MallaVisual;

    float VelocidadMovimiento;
    FVector PosicionBase;
    float TiempoAcumulado;

    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    virtual void Mover(float DeltaTime);
};