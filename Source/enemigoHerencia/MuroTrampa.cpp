#include "MuroTrampa.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "enemigoHerenciaGameMode.h" // Importante para acceder al TArray

AMuroTrampa::AMuroTrampa()
{
    // Usamos el cubo para que sea igual a los demás muros
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (MallaCubo.Succeeded()) {
        MallaVisual->SetStaticMesh(MallaCubo.Object);
    }
    bYaSeDividio = false;
}

void AMuroTrampa::BeginPlay()
{
    Super::BeginPlay();
    EstablecerColor(FLinearColor::Yellow);
}

void AMuroTrampa::Actuar(float DeltaTime)
{
    if (!bActivo || bYaSeDividio) return;

    UWorld* Mundo = GetWorld();
    AenemigoHerenciaGameMode* ModoJuego = Cast<AenemigoHerenciaGameMode>(Mundo->GetAuthGameMode());

    if (Mundo && ModoJuego)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        FVector PosActual = GetActorLocation();
        TArray<FVector> NuevasPosiciones;
        NuevasPosiciones.Add(PosActual + FVector(0.0f, 100.0f, 0.0f));  // Derecha
        NuevasPosiciones.Add(PosActual + FVector(0.0f, -100.0f, 0.0f)); // Izquierda

        for (FVector PosDestino : NuevasPosiciones)
        {
            bool bEspacioOcupado = false;

            // REQUISITO: Verificamos matemáticamente en el contenedor si ya existe un muro ahí
            for (AMuroPadre* MuroExistente : ModoJuego->ContenedorMuros)
            {
                // CORRECCIÓN: "MuroExistente" bien escrito
                if (MuroExistente && FVector::Dist(MuroExistente->GetActorLocation(), PosDestino) < 50.0f)
                {
                    bEspacioOcupado = true;
                    break;
                }
            }

            // Si el espacio está libre en el contenedor, spawneamos
            if (!bEspacioOcupado)
            {
                AMuroPadre* Nuevo = Mundo->SpawnActor<AMuroPadre>(AMuroPadre::StaticClass(), PosDestino, FRotator::ZeroRotator, SpawnParams);
                if (Nuevo)
                {
                    ModoJuego->ContenedorMuros.Add(Nuevo); // Lo metemos al contenedor para que Unreal lo siga rastreando
                }
            }
        }

        bYaSeDividio = true;
        bActivo = false;
    }
}