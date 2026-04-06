// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "enemigoHerenciaGameMode.generated.h"

UCLASS(MinimalAPI)
class AenemigoHerenciaGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AenemigoHerenciaGameMode();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// ==========================================
	// REQUISITO: Contenedores (TArray)
	// ==========================================

	// Contenedor para las naves enemigas
	UPROPERTY(VisibleAnywhere, Category = "Contenedores")
	TArray<AActor*> ContenedorActores;

	// Contenedor exclusivo para los muros del laberinto
	UPROPERTY(VisibleAnywhere, Category = "Contenedores")
	TArray<class AMuroPadre*> ContenedorMuros;
};