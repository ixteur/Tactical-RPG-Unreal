 // Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/ModifierSwitch.h"


#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"

void AModifierSwitch::ApplyModification()
{
    FVector Origin = ModificaterBox->GetComponentLocation();
    FVector Extents = ModificaterBox->GetScaledBoxExtent();

    FVector GridLocation = Grid->GetActorLocation();
    float HalfTile = Grid->TileSize / 2;

    int32 MinX = FMath::FloorToInt((Origin.X - Extents.X - (GridLocation.X - HalfTile)) / Grid->TileSize);
    int32 MaxX = FMath::FloorToInt((Origin.X + Extents.X - (GridLocation.X - HalfTile)) / Grid->TileSize);

    int32 MinY = FMath::FloorToInt((Origin.Y - Extents.Y - (GridLocation.Y - HalfTile)) / Grid->TileSize);
    int32 MaxY = FMath::FloorToInt((Origin.Y + Extents.Y - (GridLocation.Y - HalfTile)) / Grid->TileSize);


    for (int32 x = MinX; x <= MaxX; x++)
    {
        for (int32 y = MinY; y <= MaxY; y++)
        {
            int index = x * Grid->TileCount + y;
            FTileData* fileData = Grid->GridData.Find(index);
            if (fileData)
            {
                fileData->Types = TypesTiles;
                fileData->ObstacleDimension = Dimension;

            }

        }
    }

}




void AModifierSwitch::OnRefreshDimension_Implementation(EDimension NewWorldDim)
{

    if (Dimension != NewWorldDim)
    {
        Mesh->SetMaterial(0, GhostMaterial);

    }
    else
    {
        Mesh->SetMaterial(0, NormalMaterial);

    }

}