// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	TriggerEvent();
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyActor::TriggerEvent()
{
	FVector CurrentLocation = GetActorLocation();
	int32 cnt = 0;
	for (int32 i = 0; i < 10; i++)
		if (Move(i))
			cnt++;
	
	for (int32 i = 0; i < 10; i++) Turn();
	
	GEngine->AddOnScreenDebugMessage(
		-1, 
		10, 
		FColor::Green, 
		FString::Printf(TEXT("total move distance is %f "), FVector::Dist(CurrentLocation, GetActorLocation()))
	);
	
	GEngine->AddOnScreenDebugMessage(
		-1, 
		10, 
		FColor::Green, 
		FString::Printf(TEXT("total move count is %d "), cnt)
	);
}

bool AMyActor::Move(int32 i)
{
	if (FMath::RandRange(0, 1) == 0)	return false;

	FVector Target;
	Target.X = FMath::RandRange(-50.0, 50.0);
	Target.Y = FMath::RandRange(-50.0, 50.0);
	Target.Z = 0;

	AddActorWorldOffset(Target);
	FVector CurrentLocation = GetActorLocation();
	FString a = FString::Printf(TEXT("%d moves "), i+1);
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 10, FColor::Blue, a+(*CurrentLocation.ToString()));
	}
	UE_LOG(LogTemp, Warning, TEXT("%d moves %s"), i+1, *CurrentLocation.ToString());
	
	return true;
}

void AMyActor::Turn()
{
	FRotator DeltaRotation;
	DeltaRotation.Yaw = FMath::FRandRange(-180.0, 180.0);
	DeltaRotation.Pitch = 0;
	DeltaRotation.Roll = 0;
	AddActorWorldRotation(DeltaRotation);
	FRotator CurrentRotation = GetActorRotation();
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, *CurrentRotation.ToString());
	}
	UE_LOG(LogTemp, Warning, TEXT("%s"), *CurrentRotation.ToString());

}
