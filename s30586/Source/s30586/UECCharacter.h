// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "UECCharacter.generated.h"

UCLASS()
class S30586_API AUECCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AUECCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Move(const FInputActionValue& InputActionValue); //ruch postaci
	void Look(const FInputActionValue& InputActionValue); //obracanie kamery

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	class UCameraComponent* Camera;


	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* JumpAction; //skok (spacja)

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* MoveAction; //ruch (wasd)

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* LookAction; //rozgladanie (mysz)
};
