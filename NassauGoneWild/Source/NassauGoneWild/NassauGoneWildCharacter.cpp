// Copyright Epic Games, Inc. All Rights Reserved.

#include "NassauGoneWildCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "NassauGoneWild.h"

ANassauGoneWildCharacter::ANassauGoneWildCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void ANassauGoneWildCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ANassauGoneWildCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ANassauGoneWildCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ANassauGoneWildCharacter::Look);
	}
	else
	{
		UE_LOG(LogNassauGoneWild, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ANassauGoneWildCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ANassauGoneWildCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ANassauGoneWildCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ANassauGoneWildCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ANassauGoneWildCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ANassauGoneWildCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}
// Copyright Nassau Gone Wild. All Rights Reserved.
// Implementação da classe principal do personagem

#include "NassauCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"

// ================== CONSTRUTOR ==================
ANassauCharacter::ANassauCharacter()
{
    // Configurar tamanho da cápsula de colisão
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

    // Não rodar o personagem com a rotação do controlador
    // Deixar apenas a câmera rodar
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // ================== CONFIGURAÇÃO DE MOVIMENTO ==================
    // Aplicando conceitos de Simulação da Física do Estado da Arte
    
    // Personagem roda na direção do movimento
    GetCharacterMovement()->bOrientRotationToMovement = true;
    
    // Taxa de rotação para transições suaves
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
    
    // Velocidade do salto - Aplicando "Adicionar um Impulso"
    GetCharacterMovement()->JumpZVelocity = 700.f;
    
    // Controlo no ar para movimento mais responsivo
    GetCharacterMovement()->AirControl = 0.35f;
    
    // Velocidade inicial de caminhada
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    
    // Velocidade mínima para movimento analógico
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    
    // Desaceleração ao parar de andar
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

    // ================== CONFIGURAÇÃO DA CÂMERA ==================
    // Implementando Controlo da Rotação do Estado da Arte
    
    // Criar o spring arm (boom) da câmera
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    
    // Distância da câmera ao personagem
    CameraBoom->TargetArmLength = 400.0f;
    
    // Rodar o boom baseado na rotação do controlador
    CameraBoom->bUsePawnControlRotation = true;
    
    // Configurações de lag para movimento suave
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 3.0f;

    // Criar a câmera de seguimento
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    
    // Câmera não roda relativamente ao boom
    FollowCamera->bUsePawnControlRotation = false;

    // Ativar tick para atualizar metabolismo
    PrimaryActorTick.bCanEverTick = true;
}

// ================== BEGIN PLAY ==================
void ANassauCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Adicionar o contexto de mapeamento de input
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            // Adicionar o contexto de input com prioridade 0 (máxima)
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
            
            // Log de debug para confirmar inicialização
            UE_LOG(LogTemp, Warning, TEXT("Nassau Character: Input mapping context adicionado"));
        }
    }

    // Inicializar valores de metabolismo
    Health = MaxHealth;
    Stamina = MaxStamina;
    Hunger = 100.0f;
    Thirst = 100.0f;
}

// ================== TICK ==================
void ANassauCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    // Atualizar sistema de metabolismo a cada frame
    UpdateMetabolism(DeltaTime);
    
    // Regenerar stamina quando não está em sprint
    if (!bIsSprinting && Stamina < MaxStamina)
    {
        RegenerateStamina(DeltaTime);
    }

    // Debug: Mostrar stats no ecrã (remover em produção)
    #if WITH_EDITOR
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Green, 
            FString::Printf(TEXT("Health: %.1f | Stamina: %.1f"), Health, Stamina));
        GEngine->AddOnScreenDebugMessage(2, 0.0f, FColor::Yellow, 
            FString::Printf(TEXT("Hunger: %.1f | Thirst: %.1f"), Hunger, Thirst));
    }
    #endif
}

// ================== SETUP INPUT ==================
void ANassauCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    // Usar Enhanced Input Component
    if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Saltar - usando sistema de impulso vertical
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

        // Movimento - Aplicando Adição e Multiplicação de Vetores
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ANassauCharacter::Move);

        // Rotação da câmera - Controlo da Rotação
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ANassauCharacter::Look);

        // Sprint
        EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ANassauCharacter::StartSprint);
        EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ANassauCharacter::StopSprint);
    }
}

// ================== MOVIMENTO ==================
void ANassauCharacter::Move(const FInputActionValue& Value)
{
    // Extrair o vetor 2D do input
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // Obter a rotação do controlador (câmera)
        const FRotator Rotation = Controller->GetControlRotation();
        
        // Criar rotação apenas com Yaw (rotação horizontal)
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        // Calcular vetor frontal - Aplicando Vetor Frontal do Estado da Arte
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        
        // Calcular vetor direito
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        // Aplicar movimento - Adição de Vetores
        // MovementVector.Y = Forward/Backward (W/S)
        // MovementVector.X = Right/Left (A/D)
        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

// ================== ROTAÇÃO DA CÂMERA ==================
void ANassauCharacter::Look(const FInputActionValue& Value)
{
    // Extrair o vetor 2D do input do rato/gamepad
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // Adicionar input de rotação Yaw (horizontal)
        AddControllerYawInput(LookAxisVector.X);
        
        // Adicionar input de rotação Pitch (vertical)
        AddControllerPitchInput(LookAxisVector.Y);
    }
}

// ================== SPRINT ==================
void ANassauCharacter::StartSprint()
{
    // Verificar se tem stamina suficiente para começar sprint
    if (Stamina > 10.0f)
    {
        bIsSprinting = true;
        
        // Alterar velocidade máxima de movimento
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
        
        UE_LOG(LogTemp, Warning, TEXT("Sprint iniciado"));
    }
    else
    {
        // Feedback ao jogador que não tem stamina
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Sem stamina para sprint!"));
        }
    }
}

void ANassauCharacter::StopSprint()
{
    bIsSprinting = false;
    
    // Retornar à velocidade normal
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    
    UE_LOG(LogTemp, Warning, TEXT("Sprint parado"));
}

// ================== SISTEMA DE METABOLISMO ==================
void ANassauCharacter::UpdateMetabolism(float DeltaTime)
{
    // ===== ATUALIZAÇÃO DE FOME E SEDE =====
    // Fome diminui mais devagar que sede (realista)
    Hunger = FMath::Clamp(Hunger - (DeltaTime * 0.5f), 0.0f, 100.0f);
    Thirst = FMath::Clamp(Thirst - (DeltaTime * 1.0f), 0.0f, 100.0f);
    
    // ===== CONSUMO DE STAMINA DURANTE SPRINT =====
    if (bIsSprinting && GetVelocity().Size() > 0)
    {
        // Só consome stamina se estiver realmente em movimento
        ConsumeStamina(DeltaTime * SprintStaminaCost);
        
        // Parar sprint se ficar sem stamina
        if (Stamina <= 0)
        {
            StopSprint();
            
            // Aplicar penalização por exaustão
            TakeDamage(5.0f);
            
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Exausto! Perdeu vida!"));
            }
        }
    }
    
    // ===== EFEITOS DE FOME/SEDE NA SAÚDE =====
    if (Hunger <= 0 || Thirst <= 0)
    {
        // Perder vida quando faminto ou desidratado
        TakeDamage(DeltaTime * 2.0f);
        
        // Avisar o jogador
        if (Hunger <= 0 && FMath::IsNearlyZero(FMath::Fmod(GetGameTimeSinceCreation(), 5.0f), 0.1f))
        {
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, TEXT("Faminto! A perder vida!"));
            }
        }
        
        if (Thirst <= 0 && FMath::IsNearlyZero(FMath::Fmod(GetGameTimeSinceCreation(), 5.0f), 0.1f))
        {
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Blue, TEXT("Desidratado! A perder vida!"));
            }
        }
    }
    
    // ===== VERIFICAR MORTE =====
    if (Health <= 0 && IsAlive())
    {
        // Trigger death (implementar animação e game over depois)
        Health = 0.0f;
        
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("MORREU!"));
        }
        
        // Desativar movimento
        GetCharacterMovement()->DisableMovement();
        
        // TODO: Implementar sistema de respawn
    }
}

// ================== GESTÃO DE STAMINA ==================
void ANassauCharacter::ConsumeStamina(float Amount)
{
    // Reduzir stamina, garantindo que não fica negativa
    Stamina = FMath::Clamp(Stamina - Amount, 0.0f, MaxStamina);
}

void ANassauCharacter::RegenerateStamina(float DeltaTime)
{
    // Regenerar stamina baseado na taxa de regeneração
    // Regenera mais rápido se bem alimentado e hidratado
    float RegenMultiplier = 1.0f;
    
    if (Hunger > 50.0f && Thirst > 50.0f)
    {
        RegenMultiplier = 1.5f; // Regenera 50% mais rápido
    }
    
    Stamina = FMath::Clamp(Stamina + (DeltaTime * StaminaRegenRate * RegenMultiplier), 0.0f, MaxStamina);
}

// ================== SISTEMA DE DANO E CURA ==================
void ANassauCharacter::TakeDamage(float DamageAmount)
{
    // Aplicar dano, garantindo que não fica negativo
    Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
    
    // Log para debug
    UE_LOG(LogTemp, Warning, TEXT("Dano recebido: %.1f | Vida atual: %.1f"), DamageAmount, Health);
}

void ANassauCharacter::Heal(float HealAmount)
{
    // Curar, garantindo que não excede o máximo
    Health = FMath::Clamp(Health + HealAmount, 0.0f, MaxHealth);
    
    // Log para debug
    UE_LOG(LogTemp, Warning, TEXT("Curado: %.1f | Vida atual: %.1f"), HealAmount, Health);
}