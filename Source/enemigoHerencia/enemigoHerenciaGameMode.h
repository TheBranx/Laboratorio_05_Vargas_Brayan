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

	UPROPERTY()
	class AFacade* FachadaJuego;

	TArray<AActor*> ContenedorActores;

	TArray<class AMuroPadre*> ContenedorMuros;
};