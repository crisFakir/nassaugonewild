# Tutorial Detalhado: Character Controller e Sistema de Movimento no Unreal Engine 5

## Índice
1. [Conceitos Fundamentais](#conceitos-fundamentais)
2. [Anatomia do Character Controller](#anatomia-do-character-controller)
3. [Sistema de Movimento Detalhado](#sistema-de-movimento-detalhado)
4. [Implementação Passo-a-Passo](#implementação-passo-a-passo)
5. [Personalização e Expansão](#personalização-e-expansão)

---

## 1. Conceitos Fundamentais

### 1.1 O que é um Character Controller?

O **Character Controller** é o cérebro do personagem no jogo. É uma classe especial no Unreal Engine que:
- Recebe e processa inputs do jogador (teclado, rato, gamepad)
- Traduz esses inputs em comandos de movimento
- Gerencia a câmera e perspetiva
- Controla a física e colisões do personagem

### 1.2 Componentes Principais

```
Character Controller
├── Player Controller (Cérebro)
├── Character Class (Corpo)
├── Movement Component (Física)
└── Camera System (Visão)
```

### 1.3 Fluxo de Dados

```
Input do Jogador → Player Controller → Character → Movement Component → Animação
                                     ↓
                                  Câmera
```

---

## 2. Anatomia do Character Controller

### 2.1 Player Controller (APlayerController)

**O que é**: Classe que representa o jogador humano e processa inputs.

**Localização no Template**: 
- `Content/ThirdPerson/Blueprints/BP_ThirdPersonPlayerController`

**Responsabilidades**:
- Receber inputs do hardware
- Possuir (possess) o personagem
- Gerenciar a UI/HUD
- Controlar a câmera

**Componentes Chave**:
```cpp
class APlayerController : public AController
{
    // Input Component - Recebe e mapeia inputs
    UInputComponent* InputComponent;
    
    // Personagem atualmente controlado
    APawn* ControlledPawn;
    
    // Sistema de input melhorado (UE5)
    UEnhancedInputComponent* EnhancedInputComponent;
}
```

### 2.2 Character Class (ACharacter)

**O que é**: A representação física do personagem no mundo.

**Localização no Template**:
- `Content/ThirdPerson/Blueprints/BP_ThirdPersonCharacter`

**Componentes**:

```cpp
class ACharacter : public APawn
{
    // COMPONENTE 1: Cápsula de Colisão
    UCapsuleComponent* CapsuleComponent;
    // - Define o espaço físico do personagem
    // - Altura: ~180 unidades (1.8m)
    // - Raio: ~42 unidades (0.42m)
    
    // COMPONENTE 2: Mesh Esquelética
    USkeletalMeshComponent* Mesh;
    // - Modelo 3D visual do personagem
    // - Sistema de ossos para animação
    // - Sockets para anexar objetos
    
    // COMPONENTE 3: Componente de Movimento
    UCharacterMovementComponent* CharacterMovement;
    // - Controla toda a física de movimento
    // - Velocidades, aceleração, fricção
    // - Estados: Walking, Falling, Swimming, Flying
    
    // COMPONENTE 4: Arrow Component (Debug)
    UArrowComponent* ArrowComponent;
    // - Mostra direção frontal no editor
}
```

### 2.3 Character Movement Component

**O que é**: O motor de física que move o personagem.

**Parâmetros Importantes**:

```cpp
// VELOCIDADES
MaxWalkSpeed = 500.0f;           // Velocidade máxima a andar (cm/s)
MaxWalkSpeedCrouched = 300.0f;   // Velocidade agachado
MaxSwimSpeed = 300.0f;            // Velocidade a nadar
MaxFlySpeed = 600.0f;             // Velocidade a voar

// ACELERAÇÃO
MaxAcceleration = 2048.0f;        // Quão rápido atinge velocidade máxima
BrakingDecelerationWalking = 2048.0f; // Quão rápido para

// SALTO
JumpZVelocity = 420.0f;           // Força do salto
AirControl = 0.35f;               // Controlo no ar (0-1)

// GRAVIDADE
GravityScale = 1.0f;              // Multiplicador de gravidade

// FRICÇÃO
GroundFriction = 8.0f;            // Fricção com o chão
BrakingFriction = 0.0f;           // Fricção ao travar

// ROTAÇÃO
RotationRate = FRotator(0, 500, 0); // Graus por segundo
bOrientRotationToMovement = true;    // Roda na direção do movimento
```

---

## 3. Sistema de Movimento Detalhado

### 3.1 Enhanced Input System (UE5)

O Unreal Engine 5 usa um novo sistema de input mais flexível:

**Input Mapping Context** (`Content/ThirdPerson/Input/IMC_Default`):
- Define que teclas fazem o quê
- Permite múltiplos contextos (a pé, a nadar, a conduzir)

**Input Actions** (`Content/ThirdPerson/Input/Actions/`):
- `IA_Move`: Movimento WASD
- `IA_Look`: Rotação do rato
- `IA_Jump`: Barra de espaço

### 3.2 Como o Movimento Funciona

#### Passo 1: Input Recebido
```cpp
// No PlayerController
void SetupInputComponent()
{
    // Liga a ação "Move" à função Move
    EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerController::Move);
}
```

#### Passo 2: Processamento do Input
```cpp
void Move(const FInputActionValue& Value)
{
    // Value é um Vector2D (X=Frente/Trás, Y=Esquerda/Direita)
    FVector2D MovementVector = Value.Get<FVector2D>();
    
    // Obtém a rotação da câmera
    FRotator Rotation = GetControlRotation();
    FRotator YawRotation(0, Rotation.Yaw, 0);
    
    // Calcula direções no mundo
    FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
    
    // Aplica movimento
    AddMovementInput(ForwardDirection, MovementVector.X);
    AddMovementInput(RightDirection, MovementVector.Y);
}
```

#### Passo 3: Aplicação da Física
```cpp
// No CharacterMovementComponent (a cada frame)
void TickComponent(float DeltaTime)
{
    // 1. Calcula aceleração baseada no input
    Acceleration = GetPendingInputVector() * MaxAcceleration;
    
    // 2. Aplica aceleração à velocidade
    Velocity += Acceleration * DeltaTime;
    
    // 3. Limita velocidade máxima
    if (Velocity.Size() > MaxWalkSpeed)
        Velocity = Velocity.GetSafeNormal() * MaxWalkSpeed;
    
    // 4. Aplica fricção
    Velocity -= Velocity * GroundFriction * DeltaTime;
    
    // 5. Move o personagem
    FVector Delta = Velocity * DeltaTime;
    SafeMoveUpdatedComponent(Delta);
    
    // 6. Verifica colisões e ajusta
    if (HitResult.bBlockingHit)
        SlideAlongSurface(Delta, HitResult);
}
```

### 3.3 Sistema de Câmera

**Spring Arm Component**:
```cpp
// Braço que segura a câmera
USpringArmComponent* CameraBoom;

TargetArmLength = 400.0f;        // Distância da câmera
bUsePawnControlRotation = true;  // Roda com o rato
bEnableCameraLag = true;         // Suavização
CameraLagSpeed = 3.0f;           // Velocidade de suavização
```

**Camera Component**:
```cpp
UCameraComponent* FollowCamera;

FieldOfView = 90.0f;              // Campo de visão
```

---

## 4. Implementação Passo-a-Passo

### 4.1 Criar um Character Controller Personalizado

#### Passo 1: Criar Nova Classe C++
1. No Unreal Editor: `Tools → New C++ Class`
2. Escolher `Character` como parent class
3. Nome: `NassauCharacter`

#### Passo 2: Header File (NassauCharacter.h)
```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "NassauCharacter.generated.h"

UCLASS()
class NASSAUGONEWILD_API ANassauCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ANassauCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    
    // Componentes de Câmera
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera)
    class USpringArmComponent* CameraBoom;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera)
    class UCameraComponent* FollowCamera;
    
    // Input Actions
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
    class UInputMappingContext* DefaultMappingContext;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
    class UInputAction* MoveAction;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
    class UInputAction* LookAction;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
    class UInputAction* JumpAction;
    
    // Funções de Movimento
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    
    // Sistema de Stamina (Nassau específico)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nassau|Stats")
    float MaxStamina = 100.0f;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nassau|Stats")
    float CurrentStamina;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nassau|Movement")
    float SprintSpeed = 900.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nassau|Movement")
    float WalkSpeed = 500.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nassau|Movement")
    float StaminaDrainRate = 10.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nassau|Movement")
    float StaminaRegenRate = 5.0f;

public:
    virtual void Tick(float DeltaTime) override;
    
    // Funções públicas para Sprint
    UFUNCTION(BlueprintCallable, Category = "Nassau|Movement")
    void StartSprint();
    
    UFUNCTION(BlueprintCallable, Category = "Nassau|Movement")
    void StopSprint();
    
    UFUNCTION(BlueprintPure, Category = "Nassau|Stats")
    float GetStaminaPercent() const { return CurrentStamina / MaxStamina; }
    
private:
    bool bIsSprinting = false;
    void UpdateStamina(float DeltaTime);
};
```

#### Passo 3: Implementation File (NassauCharacter.cpp)
```cpp
#include "NassauCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

ANassauCharacter::ANassauCharacter()
{
    // Configurar Tick
    PrimaryActorTick.bCanEverTick = true;
    
    // Configurar Cápsula de Colisão
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
    
    // Configurar Movimento
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
    GetCharacterMovement()->JumpZVelocity = 420.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
    
    // Criar Spring Arm (segura a câmera)
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 400.0f;
    CameraBoom->bUsePawnControlRotation = true;
    
    // Criar Câmera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    
    // Inicializar Stamina
    CurrentStamina = MaxStamina;
}

void ANassauCharacter::BeginPlay()
{
    Super::BeginPlay();
    
    // Adicionar Input Mapping Context
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = 
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
                PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }
}

void ANassauCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    
    if (UEnhancedInputComponent* EnhancedInputComponent = 
        CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Movimento
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, 
            this, &ANassauCharacter::Move);
        
        // Olhar
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, 
            this, &ANassauCharacter::Look);
        
        // Saltar
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, 
            this, &ACharacter::Jump);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, 
            this, &ACharacter::StopJumping);
    }
}

void ANassauCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    UpdateStamina(DeltaTime);
}

void ANassauCharacter::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();
    
    if (Controller != nullptr)
    {
        // Obter rotação do controller
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        
        // Obter direção frontal
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        
        // Obter direção direita
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        
        // Adicionar movimento
        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void ANassauCharacter::Look(const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();
    
    if (Controller != nullptr)
    {
        // Adicionar input de rotação
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
    }
}

void ANassauCharacter::StartSprint()
{
    if (CurrentStamina > 0)
    {
        bIsSprinting = true;
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void ANassauCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ANassauCharacter::UpdateStamina(float DeltaTime)
{
    if (bIsSprinting && GetVelocity().Size() > 0)
    {
        // Drenar stamina durante sprint
        CurrentStamina = FMath::Clamp(CurrentStamina - StaminaDrainRate * DeltaTime, 
            0.0f, MaxStamina);
        
        // Parar sprint se stamina acabar
        if (CurrentStamina <= 0)
        {
            StopSprint();
        }
    }
    else
    {
        // Regenerar stamina
        CurrentStamina = FMath::Clamp(CurrentStamina + StaminaRegenRate * DeltaTime, 
            0.0f, MaxStamina);
    }
}
```

### 4.2 Configurar no Editor

#### Passo 1: Compilar
1. No Unreal: `Compile` button ou Ctrl+Alt+F11
2. Aguardar compilação bem-sucedida

#### Passo 2: Criar Blueprint
1. Content Browser → Create → Blueprint Class
2. Parent: `NassauCharacter`
3. Nome: `BP_NassauCharacter`

#### Passo 3: Configurar Blueprint
1. Abrir `BP_NassauCharacter`
2. Adicionar Skeletal Mesh (modelo 3D)
3. Configurar Animation Blueprint
4. Ajustar valores de movimento

#### Passo 4: Configurar Game Mode
1. Create → Blueprint Class → Game Mode Base
2. Nome: `BP_NassauGameMode`
3. Default Pawn Class: `BP_NassauCharacter`

---

## 5. Personalização e Expansão

### 5.1 Adicionar Sistema de Metabolismo

```cpp
// No header
USTRUCT(BlueprintType)
struct FMetabolismData
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Hunger = 100.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Thirst = 100.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Health = 100.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Temperature = 37.0f;
};

// Na classe
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nassau|Metabolism")
FMetabolismData MetabolismData;

void UpdateMetabolism(float DeltaTime)
{
    // Reduzir fome e sede com o tempo
    MetabolismData.Hunger -= 0.5f * DeltaTime;
    MetabolismData.Thirst -= 1.0f * DeltaTime;
    
    // Afetar saúde se fome/sede muito baixas
    if (MetabolismData.Hunger < 20.0f || MetabolismData.Thirst < 20.0f)
    {
        MetabolismData.Health -= 0.2f * DeltaTime;
    }
}
```

### 5.2 Adicionar Estados de Movimento

```cpp
UENUM(BlueprintType)
enum class EMovementState : uint8
{
    Walking     UMETA(DisplayName = "Walking"),
    Running     UMETA(DisplayName = "Running"),
    Sprinting   UMETA(DisplayName = "Sprinting"),
    Crouching   UMETA(DisplayName = "Crouching"),
    Swimming    UMETA(DisplayName = "Swimming"),
    Climbing    UMETA(DisplayName = "Climbing")
};

// Na classe
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nassau|Movement")
EMovementState CurrentMovementState = EMovementState::Walking;

void UpdateMovementState()
{
    if (GetCharacterMovement()->IsSwimming())
        CurrentMovementState = EMovementState::Swimming;
    else if (GetCharacterMovement()->IsCrouching())
        CurrentMovementState = EMovementState::Crouching;
    else if (bIsSprinting)
        CurrentMovementState = EMovementState::Sprinting;
    else if (GetVelocity().Size() > WalkSpeed * 0.5f)
        CurrentMovementState = EMovementState::Running;
    else
        CurrentMovementState = EMovementState::Walking;
}
```

### 5.3 Sistema de Interação

```cpp
// Componente de deteção
UPROPERTY(VisibleAnywhere)
class USphereComponent* InteractionSphere;

// No construtor
InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
InteractionSphere->SetupAttachment(RootComponent);
InteractionSphere->SetSphereRadius(150.0f);

// Função de interação
void Interact()
{
    TArray<AActor*> OverlappingActors;
    InteractionSphere->GetOverlappingActors(OverlappingActors);
    
    for (AActor* Actor : OverlappingActors)
    {
        if (IInteractable* Interactable = Cast<IInteractable>(Actor))
        {
            Interactable->OnInteract(this);
            break;
        }
    }
}
```

---

## Resumo para Apresentação no Relatório

### Pontos Chave a Explicar:

1. **Arquitetura MVC**:
   - Model: Character e seus dados
   - View: Camera e UI
   - Controller: PlayerController

2. **Sistema de Input Moderno**:
   - Enhanced Input System (UE5)
   - Contextos dinâmicos
   - Mapeamento flexível

3. **Física e Movimento**:
   - Character Movement Component
   - Estados de movimento
   - Interpolação e suavização

4. **Extensibilidade**:
   - Herança de classes
   - Componentes modulares
   - Blueprint vs C++

5. **Otimização**:
   - Tick management
   - LOD (Level of Detail)
   - Network replication ready

### Diagramas Recomendados:

1. **Diagrama de Classes UML**:
   - Hierarquia Character
   - Componentes
   - Interfaces

2. **Diagrama de Sequência**:
   - Fluxo input → movimento
   - Update loop

3. **Diagrama de Estados**:
   - Estados de movimento
   - Transições

4. **Fluxograma**:
   - Processo de decisão de movimento
   - Sistema de stamina

---

## Próximos Passos de Implementação

1. **Implementar o código acima**
2. **Testar movimento básico**
3. **Adicionar animações**
4. **Implementar UI para stamina**
5. **Adicionar sons de passos**
6. **Sistema de interação básico**
7. **Mini-game de cozinha simples**

Este documento serve como base técnica completa para explicar no relatório como funciona e como implementar um Character Controller personalizado no Unreal Engine 5.