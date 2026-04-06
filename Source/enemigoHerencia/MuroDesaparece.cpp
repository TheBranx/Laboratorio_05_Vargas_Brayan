#include "MuroDesaparece.h"
#include "UObject/ConstructorHelpers.h"

AMuroDesaparece::AMuroDesaparece()
{
    // Asignar la malla visual
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (MallaCubo.Succeeded())
    {
        MallaVisual->SetStaticMesh(MallaCubo.Object);
    }
}

void AMuroDesaparece::BeginPlay()
{
    Super::BeginPlay();
    // Establecer el color verde al iniciar el juego
    EstablecerColor(FLinearColor::Green);
}

void AMuroDesaparece::Actuar(float DeltaTime)
{
    if (!bActivo) return;

    TiempoAcumulado += DeltaTime;

    // Si ya pasaron 3 segundos de estar escondido
    if (TiempoAcumulado >= 3.0f)
    {
        bActivo = false;
        TiempoAcumulado = 0.0f;
        SetActorHiddenInGame(false); // Vuelve a ser visible
        SetActorEnableCollision(true); // Vuelve a ser sólido
        return;
    }

    // Mientras no pasen los 3 segundos, se mantiene invisible y se puede atravesar
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
}