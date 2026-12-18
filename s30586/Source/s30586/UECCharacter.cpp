// Fill out your copyright notice in the Description page of Project Settings.


#include "UECCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h" 

// Sets default values
AUECCharacter::AUECCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;


	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(RootComponent); 
	SpringArm->TargetArmLength = 400.0f; //odleglosc
	SpringArm->bUsePawnControlRotation = true; //obracanie z myszka

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = true;

	bUseControllerRotationPitch = false; //postac nie pochyla sie z myszka
	bUseControllerRotationYaw = false; //postac nie obraca sie z myszka
	bUseControllerRotationRoll = false; //postac nie przechyla sie na boki

	GetCharacterMovement()->bOrientRotationToMovement = true; //obracanie w strone ruchu

}

// Called when the game starts or when spawned
void AUECCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AUECCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AUECCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);


	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) 
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump); //skok
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping); //puszczenie = koniec skoku
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUECCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUECCharacter::Look);
	}
}

void AUECCharacter::Move(const FInputActionValue& InputActionValue)
{
	FVector2D MovementVector = InputActionValue.Get<FVector2D>(); //x = prawo/lewo, y = przod/tyl

	if (!GetController()) return;

	const FRotator Rotation = GetController()->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0); //tylko obrot w poziomie

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);
}

void AUECCharacter::Look(const FInputActionValue& InputActionValue)
{
	FVector2D LookVector = InputActionValue.Get<FVector2D>(); 

	if (!GetController()) return;

	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y);
}