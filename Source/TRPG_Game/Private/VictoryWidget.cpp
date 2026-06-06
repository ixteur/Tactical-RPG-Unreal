// Fill out your copyright notice in the Description page of Project Settings.


#include "VictoryWidget.h"

void UVictoryWidget::SetupStats(int32 TotalUnit, int32 RoundPlay, FString UnitName)
{
    if (UnitAlive)
        UnitAlive->SetText(FText::AsNumber(TotalUnit));

    if (Round)
        Round->SetText(FText::AsNumber(RoundPlay));

    if (UnitPlay)
        UnitPlay->SetText(FText::FromString(UnitName));


}
