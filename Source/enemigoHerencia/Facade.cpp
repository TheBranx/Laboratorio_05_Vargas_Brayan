#include "Facade.h"
#include "Engine/World.h"
#include "EnemigoPadre.h"
#include "EnemigoAcuatico.h"
#include "EnemigoAereo.h"
#include "EnemigoTerrestre.h"
#include "MuroPadre.h"
#include "MuroMovil.h"
#include "MuroTrampa.h"
#include "MuroDesaparece.h"

AFacade::AFacade()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AFacade::ConstruirLaberintoCompleto(TArray<AMuroPadre*>& ContenedorMuros, FVector PosicionJugador)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    int32 Filas = 25;
    int32 Columnas = 25;
    float Espaciado = 100.0f;

    TArray<int32> MapaLaberinto;
    GenerarCaminosAleatorios(Filas, Columnas, MapaLaberinto);

    float OffsetX = PosicionJugador.X - (Filas * Espaciado) / 2.0f;
    float OffsetY = PosicionJugador.Y - (Columnas * Espaciado) / 2.0f;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    for (int i = 0; i < Filas; i++)
    {
        for (int j = 0; j < Columnas; j++)
        {
            if (MapaLaberinto[i * Columnas + j] == 0) continue;

            FVector PosicionMuro = FVector(OffsetX + (i * Espaciado), OffsetY + (j * Espaciado), 100.0f);

            if (FVector::Dist2D(PosicionMuro, PosicionJugador) < 600.0f) continue;

            AMuroPadre* NuevoMuro = nullptr;
            int32 Probabilidad = FMath::RandRange(1, 100);

            if (Probabilidad <= 5) NuevoMuro = Mundo->SpawnActor<AMuroMovil>(PosicionMuro, FRotator::ZeroRotator, SpawnParams);
            else if (Probabilidad <= 10) NuevoMuro = Mundo->SpawnActor<AMuroTrampa>(PosicionMuro, FRotator::ZeroRotator, SpawnParams);
            else if (Probabilidad <= 15) NuevoMuro = Mundo->SpawnActor<AMuroDesaparece>(PosicionMuro, FRotator::ZeroRotator, SpawnParams);
            else NuevoMuro = Mundo->SpawnActor<AMuroPadre>(PosicionMuro, FRotator::ZeroRotator, SpawnParams);

            if (NuevoMuro) ContenedorMuros.Add(NuevoMuro);
        }
    }
}

void AFacade::AparecerNavesEnemigas(TArray<AActor*>& ContenedorActores, FVector PosicionJugador)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    FVector PosAcuatico = PosicionJugador + FVector(0.0f, -500.0f, 50.0f);
    AEnemigoAcuatico* Acuatico = Mundo->SpawnActor<AEnemigoAcuatico>(PosAcuatico, FRotator::ZeroRotator, SpawnParams);
    if (Acuatico) { ContenedorActores.Add(Acuatico); }

    FVector PosAereo1 = PosicionJugador + FVector(300.0f, 0.0f, 300.0f);
    AEnemigoAereo* Aereo1 = Mundo->SpawnActor<AEnemigoAereo>(PosAereo1, FRotator::ZeroRotator, SpawnParams);
    if (Aereo1) { ContenedorActores.Add(Aereo1); }

    FVector PosAereo2 = PosicionJugador + FVector(500.0f, 0.0f, 300.0f);
    AEnemigoAereo* Aereo2 = Mundo->SpawnActor<AEnemigoAereo>(PosAereo2, FRotator::ZeroRotator, SpawnParams);
    if (Aereo2) { ContenedorActores.Add(Aereo2); }

    FVector PosTerrestre = PosicionJugador + FVector(0.0f, 300.0f, -100.0f);
    AEnemigoTerrestre* Terrestre = Mundo->SpawnActor<AEnemigoTerrestre>(PosTerrestre, FRotator::ZeroRotator, SpawnParams);
    if (Terrestre) { ContenedorActores.Add(Terrestre); }
}

void AFacade::ActualizarEntidades(float DeltaTime, TArray<AActor*>& Naves, TArray<AMuroPadre*>& Muros)
{
    for (AActor* Actor : Naves)
    {
        if (AEnemigoPadre* Enemigo = Cast<AEnemigoPadre>(Actor)) Enemigo->Mover(DeltaTime);
    }

    for (AMuroPadre* Muro : Muros)
    {
        if (Muro) Muro->Actuar(DeltaTime);
    }
}

void AFacade::GenerarCaminosAleatorios(int32 Filas, int32 Columnas, TArray<int32>& MapaOut)
{
    MapaOut.Init(1, Filas * Columnas);
    for (int i = 1; i < Filas; i += 2)
    {
        for (int j = 1; j < Columnas; j += 2)
        {
            MapaOut[i * Columnas + j] = 0;
            if (i == 1 && j == 1) continue;
            if (i == 1) MapaOut[i * Columnas + (j - 1)] = 0;
            else if (j == 1) MapaOut[(i - 1) * Columnas + j] = 0;
            else {
                if (FMath::RandBool()) MapaOut[(i - 1) * Columnas + j] = 0;
                else MapaOut[i * Columnas + (j - 1)] = 0;
            }
        }
    }
}