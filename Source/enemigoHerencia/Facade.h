#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Facade.generated.h"

UCLASS()
class ENEMIGOHERENCIA_API AFacade : public AActor
{
    GENERATED_BODY()

public:
    AFacade();

    void ConstruirLaberintoCompleto(TArray<class AMuroPadre*>& ContenedorMuros, FVector PosicionJugador);
    void AparecerNavesEnemigas(TArray<AActor*>& ContenedorActores, FVector PosicionJugador);
    void ActualizarEntidades(float DeltaTime, TArray<AActor*>& Naves, TArray<class AMuroPadre*>& Muros);

private:
    void GenerarCaminosAleatorios(int32 Filas, int32 Columnas, TArray<int32>& MapaOut);
};