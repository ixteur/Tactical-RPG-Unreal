// Fill out your copyright notice in the Description page of Project Settings.


#include "DescriptionWidget.h"

void UDescriptionWidget::SetupInfo(FString NameUnit, FString description)
{

    if (Name)
        Name->SetText(FText::FromString(NameUnit));

 
    if (Description)
        Description->SetText(FText::FromString(description));
}
