// Copyright Nassau Gone Wild. All Rights Reserved.
// Classe principal do personagem jogável com sistema de metabolismo integrado

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "NassauCharacter.generated.h"

// Forward declarations para evitar includes desnecessários
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

/**
 * ANassauCharacter
 * 
 * Classe principal do personagem do jogador que implementa:
 * - Sistema de movimento com sprint
 * - Sistema de metabolismo (fome, sede, saúde, stamina)
 * - Integração com Enhanced Input System
 * - Câmera third-person
 */
UCLASS(config=Game)
class NASSAUGONEWILD_API ANassauCharacter : public ACharacter
{
    GENERATED_BODY()

    // ================== COMPONENTES DE CÂMERA ==================
    
    /** Spring arm que posiciona a câmera atrás do personagem */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
    class USpringArmComponent* CameraBoom;

    /** Câmera que segue o personagem */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
    class UCameraComponent* FollowCamera;

    // ================== SISTEMA DE INPUT ==================
    
    /** Context de mapeamento de input principal */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    class UInputMappingContext* DefaultMappingContext;

    /** Ação de input para saltar */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    class UInputAction* JumpAction;

    /** Ação de input para movimento */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    class UInputAction* MoveAction;

    /** Ação de input para rotação da câmera */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    class UInputAction* LookAction;

    /** Ação de input para sprint */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    class UInputAction* SprintAction;

public:
    // ================== CONSTRUTOR ==================
    ANassauCharacter();

    // ================== SISTEMA DE METABOLISMO ==================
    
    /** Vida atual do personagem (0-100) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Metabolism", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float Health = 100.0f;
    
    /** Vida máxima do personagem */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Metabolism")
    float MaxHealth = 100.0f;
    
    /** Stamina atual (usada para sprint e ações) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Metabolism", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float Stamina = 100.0f;
    
    /** Stamina máxima */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Metabolism")
    float MaxStamina = 100.0f;
    
    /** Nível de fome (100 = saciado, 0 = faminto) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Metabolism", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float Hunger = 100.0f;
    
    /** Nível de sede (100 = hidratado, 0 = desidratado) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Metabolism", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float Thirst = 100.0f;

    // ================== SISTEMA DE MOVIMENTO ==================
    
    /** Flag que indica se o personagem está em sprint */
    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    bool bIsSprinting = false;

    /** Velocidade de caminhada normal em unidades/segundo */
    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "100.0", ClampMax = "600.0"))
    float WalkSpeed = 400.0f;

    /** Velocidade de sprint em unidades/segundo */
    UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "400.0", ClampMax = "1000.0"))
    float SprintSpeed = 700.0f;

    /** Taxa de consumo de stamina durante sprint (pontos/segundo) */
    UPROPERTY(EditDefaultsOnly, Category = "Movement")
    float SprintStaminaCost = 15.0f;

    /** Taxa de regeneração de stamina (pontos/segundo) */
    UPROPERTY(EditDefaultsOnly, Category = "Movement")
    float StaminaRegenRate = 10.0f;

protected:
    // ================== FUNÇÕES DO CICLO DE VIDA ==================
    
    /** Chamada quando o jogo começa ou quando spawned */
    virtual void BeginPlay() override;
    
    /** Chamada a cada frame */
    virtual void Tick(float DeltaTime) override;
    
    /** Configura o componente de input do jogador */
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // ================== FUNÇÕES DE INPUT ==================
    
    /** 
     * Processa input de movimento
     * @param Value Valor do input contendo direção X e Y
     */
    void Move(const FInputActionValue& Value);

    /** 
     * Processa input de rotação da câmera
     * @param Value Valor do input contendo rotação Yaw e Pitch
     */
    void Look(const FInputActionValue& Value);

    /** Inicia o modo sprint se houver stamina suficiente */
    void StartSprint();
    
    /** Para o modo sprint e retorna à velocidade normal */
    void StopSprint();

    // ================== SISTEMA DE METABOLISMO ==================
    
    /** 
     * Atualiza todos os sistemas de metabolismo
     * @param DeltaTime Tempo desde o último frame
     */
    void UpdateMetabolism(float DeltaTime);

    /** 
     * Consome stamina do personagem
     * @param Amount Quantidade de stamina a consumir
     */
    UFUNCTION(BlueprintCallable, Category = "Metabolism")
    void ConsumeStamina(float Amount);

    /** 
     * Regenera stamina do personagem
     * @param DeltaTime Tempo para calcular regeneração
     */
    UFUNCTION(BlueprintCallable, Category = "Metabolism")
    void RegenerateStamina(float DeltaTime);

    /**
     * Aplica dano ao personagem
     * @param DamageAmount Quantidade de dano a aplicar
     */
    UFUNCTION(BlueprintCallable, Category = "Metabolism")
    void TakeDamage(float DamageAmount);

    /**
     * Cura o personagem
     * @param HealAmount Quantidade de vida a restaurar
     */
    UFUNCTION(BlueprintCallable, Category = "Metabolism")
    void Heal(float HealAmount);

public:
    // ================== GETTERS PARA ACESSO EXTERNO ==================
    
    /** Retorna o componente CameraBoom */
    FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
    
    /** Retorna o componente FollowCamera */
    FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
    
    /** Verifica se o personagem está vivo */
    UFUNCTION(BlueprintCallable, Category = "Metabolism")
    bool IsAlive() const { return Health > 0.0f; }
    
    /** Verifica se o personagem tem stamina para sprint */
    UFUNCTION(BlueprintCallable, Category = "Movement")
    bool CanSprint() const { return Stamina >= 10.0f && !bIsSprinting; }
};