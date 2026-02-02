// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/EnemyHealthBarWidget.h"
#include "Components/ProgressBar.h"

void UEnemyHealthBarWidget::SetHealth(float Health)
{
	HealthBar->SetPercent(Health);
}
