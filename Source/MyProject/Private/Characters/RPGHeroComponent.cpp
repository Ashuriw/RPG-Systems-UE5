// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/RPGHeroComponent.h"

URPGHeroComponent::URPGHeroComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void URPGHeroComponent::OnRegister()
{
	Super::OnRegister();

	
	
}


// Called every frame
void URPGHeroComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

