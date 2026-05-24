// Copyright Epic Games, Inc. All Rights Reserved.

#include "enemigoHerenciaGameMode.h"
#include "enemigoHerenciaPawn.h"
#include "Facade.h"
#include "Kismet/GameplayStatics.h"

AenemigoHerenciaGameMode::AenemigoHerenciaGameMode()
{
	DefaultPawnClass = AenemigoHerenciaPawn::StaticClass();
	PrimaryActorTick.bCanEverTick = true;
}

void AenemigoHerenciaGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* Mundo = GetWorld();
	if (Mundo)
	{
		FActorSpawnParameters SpawnParams;
		FachadaJuego = Mundo->SpawnActor<AFacade>(AFacade::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

		if (FachadaJuego)
		{
			
			FVector PosicionJugador = FVector(-70.0f, 10.0f, 214.0f);

			FachadaJuego->ConstruirLaberintoCompleto(ContenedorMuros, PosicionJugador);
			FachadaJuego->AparecerNavesEnemigas(ContenedorActores, PosicionJugador);
		}
	}
}

void AenemigoHerenciaGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (FachadaJuego)
	{
		FachadaJuego->ActualizarEntidades(DeltaTime, ContenedorActores, ContenedorMuros);
	}
}