#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuroPadre.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AMuroPadre : public AActor
{
    GENERATED_BODY()
public:
    AMuroPadre();

protected:
    UPROPERTY(VisibleAnywhere, Category = "Componentes")
    class UStaticMeshComponent* MallaVisual;

    UPROPERTY(VisibleAnywhere, Category = "Componentes")
    class UBoxComponent* AreaColision; // Para detectar la interacción

    FVector PosicionBase;
    float TiempoAcumulado;
    bool bActivo; // Solo se mueve si interactúas con él

    virtual void BeginPlay() override;

    // Función para cambiar el color del muro
    void EstablecerColor(FLinearColor Color);

    // Función que se llama cuando algo choca con el muro
    UFUNCTION()
    void AlInteractuar(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

public:
    virtual void Actuar(float DeltaTime);
};