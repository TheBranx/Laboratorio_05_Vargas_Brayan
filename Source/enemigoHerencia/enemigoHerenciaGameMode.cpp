// Copyright Epic Games, Inc. All Rights Reserved.

#include "enemigoHerenciaGameMode.h"
#include "enemigoHerenciaPawn.h"

// Includes de la Jerarquía de Naves
#include "EnemigoAcuatico.h"
#include "EnemigoAereo.h"
#include "EnemigoTerrestre.h"

// Includes de la Jerarquía de Muros
#include "MuroPadre.h"
#include "MuroMovil.h"
#include "MuroTrampa.h"
#include "MuroDesaparece.h"

AenemigoHerenciaGameMode::AenemigoHerenciaGameMode()
{
	DefaultPawnClass = AenemigoHerenciaPawn::StaticClass();

	// REQUISITO OBLIGATORIO: Activar el Tick en el GameMode para el polimorfismo continuo
	PrimaryActorTick.bCanEverTick = true;
}

void AenemigoHerenciaGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* Mundo = GetWorld();
	if (Mundo)
	{
		//Forzar a Unreal a crear los actores ignorando los choques
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		// Usamos tus coordenadas exactas para que todo gire en torno a ti
		FVector PosicionJugador = FVector(-70.0f, 10.0f, 214.0f);

		// ==========================================
		// PARTE I: INSTANCIAR NAVES
		// ==========================================

		// Acuático: Un poco a la izquierda
		FVector PosicionAcuatico = PosicionJugador + FVector(0.0f, -500.0f, 50.0f);
		AEnemigoAcuatico* Acuatico = Mundo->SpawnActor<AEnemigoAcuatico>(AEnemigoAcuatico::StaticClass(), PosicionAcuatico, FRotator::ZeroRotator, SpawnParams);
		if (Acuatico) { ContenedorActores.Add(Acuatico); }

		// Aéreo: Un poco al frente y más alto
		FVector PosicionAereo = PosicionJugador + FVector(300.0f, 0.0f, 300.0f);
		AEnemigoAereo* Aereo = Mundo->SpawnActor<AEnemigoAereo>(AEnemigoAereo::StaticClass(), PosicionAereo, FRotator::ZeroRotator, SpawnParams);
		if (Aereo) { ContenedorActores.Add(Aereo); }

		// Terrestre: Un poco a la derecha
		FVector PosicionTerrestre = PosicionJugador + FVector(0.0f, 300.0f, -100.0f);
		AEnemigoTerrestre* Terrestre = Mundo->SpawnActor<AEnemigoTerrestre>(AEnemigoTerrestre::StaticClass(), PosicionTerrestre, FRotator::ZeroRotator, SpawnParams);
		if (Terrestre) { ContenedorActores.Add(Terrestre); }


		// ==========================================
		// PARTE II: GENERACIÓN DE LABERINTO GRANDE
		// ==========================================

		int32 Filas = 31;
		int32 Columnas = 31;
		float Espaciado = 100.0f;

		TArray<int32> MapaLaberinto;
		MapaLaberinto.Init(1, Filas * Columnas);

		for (int i = 1; i < Filas; i += 2)
		{
			for (int j = 1; j < Columnas; j += 2)
			{
				MapaLaberinto[i * Columnas + j] = 0;
				bool bBordeArriba = (i == 1);
				bool bBordeIzquierda = (j == 1);

				if (bBordeArriba && bBordeIzquierda) continue;
				else if (bBordeArriba) MapaLaberinto[i * Columnas + (j - 1)] = 0;
				else if (bBordeIzquierda) MapaLaberinto[(i - 1) * Columnas + j] = 0;
				else {
					if (FMath::RandBool()) MapaLaberinto[(i - 1) * Columnas + j] = 0;
					else MapaLaberinto[i * Columnas + (j - 1)] = 0;
				}
			}
		}

		// Centramos el laberinto matemáticamente en tu posición real
		float OffsetX = PosicionJugador.X - (Filas * Espaciado) / 2.0f;
		float OffsetY = PosicionJugador.Y - (Columnas * Espaciado) / 2.0f;

		for (int i = 0; i < Filas; i++)
		{
			for (int j = 0; j < Columnas; j++)
			{
				if (MapaLaberinto[i * Columnas + j] == 0) continue;

				FVector PosicionMuro = FVector(OffsetX + (i * Espaciado), OffsetY + (j * Espaciado), 100.0f);

				// --- ZONA SEGURA DINÁMICA ---
				// Si el muro intenta aparecer a menos de 600 unidades de TU POSICIÓN, no se crea.
				if (FVector::Dist2D(PosicionMuro, PosicionJugador) < 600.0f)
				{
					continue;
				}

				AMuroPadre* NuevoMuro = nullptr;
				int32 Probabilidad = FMath::RandRange(1, 100);

				// Probabilidades reducidas (5% cada especial, 85% normal)
				if (Probabilidad <= 5) {
					NuevoMuro = Mundo->SpawnActor<AMuroMovil>(AMuroMovil::StaticClass(), PosicionMuro, FRotator::ZeroRotator, SpawnParams);
				}
				else if (Probabilidad <= 10) {
					// Muro de División (Amarillo)
					NuevoMuro = Mundo->SpawnActor<AMuroTrampa>(AMuroTrampa::StaticClass(), PosicionMuro, FRotator::ZeroRotator, SpawnParams);
				}
				else if (Probabilidad <= 15) {
					NuevoMuro = Mundo->SpawnActor<AMuroDesaparece>(AMuroDesaparece::StaticClass(), PosicionMuro, FRotator::ZeroRotator, SpawnParams);
				}
				else {
					NuevoMuro = Mundo->SpawnActor<AMuroPadre>(AMuroPadre::StaticClass(), PosicionMuro, FRotator::ZeroRotator, SpawnParams);
				}

				if (NuevoMuro) {
					ContenedorMuros.Add(NuevoMuro);
				}
			}
		}
	}
}

void AenemigoHerenciaGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// ==========================================
	// POLIMORFISMO EN EJECUCIÓN (Parte I y II)
	// ==========================================

	// 1. Recorrer y ejecutar acciones de las Naves
	for (AActor* ActorActual : ContenedorActores)
	{
		AEnemigoPadre* Enemigo = Cast<AEnemigoPadre>(ActorActual);
		if (Enemigo)
		{
			Enemigo->Mover(DeltaTime);
		}
	}

	// 2. Recorrer y ejecutar acciones de los Muros
	for (AMuroPadre* Muro : ContenedorMuros)
	{
		if (Muro)
		{
			// El GameMode no necesita saber de qué color es o qué hace el muro,
			// simplemente llama a Actuar() y el polimorfismo se encarga del resto.
			Muro->Actuar(DeltaTime);
		}
	}
}