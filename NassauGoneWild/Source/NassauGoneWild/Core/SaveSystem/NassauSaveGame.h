// Copyright Nassau Gone Wild. All Rights Reserved.
// Sistema de Save/Load para persistência de dados

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "NassauSaveGame.generated.h"

/**
 * Estrutura para guardar dados de items do inventário
 */
USTRUCT(BlueprintType)
struct FInventoryItemSaveData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite)
    FString ItemID;

    UPROPERTY(BlueprintReadWrite)
    int32 Quantity;

    UPROPERTY(BlueprintReadWrite)
    int32 SlotIndex;

    FInventoryItemSaveData()
    {
        ItemID = "";
        Quantity = 0;
        SlotIndex = -1;
    }
};

/**
 * UNassauSaveGame
 * 
 * Classe responsável por serializar e deserializar dados do jogo
 * Guarda:
 * - Estado do personagem
 * - Inventário
 * - Progresso
 * - Configurações
 */
UCLASS()
class NASSAUGONEWILD_API UNassauSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    // ================== CONSTRUTOR ==================
    UNassauSaveGame();

    // ================== METADATA DO SAVE ==================
    
    /** Nome do slot de save */
    UPROPERTY(VisibleAnywhere, Category = "Save Info")
    FString SaveSlotName;

    /** Índice do utilizador (para múltiplos perfis) */
    UPROPERTY(VisibleAnywhere, Category = "Save Info")
    uint32 UserIndex;

    /** Data e hora do save */
    UPROPERTY(VisibleAnywhere, Category = "Save Info")
    FDateTime SaveDateTime;

    /** Tempo total de jogo em segundos */
    UPROPERTY(VisibleAnywhere, Category = "Save Info")
    float PlayTime;

    /** Versão do save (para compatibilidade) */
    UPROPERTY(VisibleAnywhere, Category = "Save Info")
    int32 SaveVersion;

    // ================== DADOS DO PERSONAGEM ==================
    
    /** Posição do jogador no mundo */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    FVector PlayerLocation;

    /** Rotação do jogador */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    FRotator PlayerRotation;

    /** Vida guardada */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    float SavedHealth;

    /** Vida máxima */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    float SavedMaxHealth;

    /** Stamina guardada */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    float SavedStamina;

    /** Stamina máxima */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    float SavedMaxStamina;

    /** Nível de fome */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    float SavedHunger;

    /** Nível de sede */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    float SavedThirst;

    /** Experiência total */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    int32 SavedExperience;

    /** Nível do personagem */
    UPROPERTY(VisibleAnywhere, Category = "Character")
    int32 SavedLevel;

    // ================== DADOS DO INVENTÁRIO ==================
    
    /** Items guardados no inventário */
    UPROPERTY(VisibleAnywhere, Category = "Inventory")
    TArray<FInventoryItemSaveData> SavedInventoryItems;

    /** Peso atual do inventário */
    UPROPERTY(VisibleAnywhere, Category = "Inventory")
    float SavedInventoryWeight;

    /** Items equipados (IDs) */
    UPROPERTY(VisibleAnywhere, Category = "Inventory")
    TMap<FString, FString> EquippedItems;

    // ================== DADOS DO MUNDO ==================
    
    /** Nome do mapa atual */
    UPROPERTY(VisibleAnywhere, Category = "World")
    FString CurrentMapName;

    /** Checkpoints desbloqueados */
    UPROPERTY(VisibleAnywhere, Category = "World")
    TArray<FString> UnlockedCheckpoints;

    /** Missões completadas */
    UPROPERTY(VisibleAnywhere, Category = "World")
    TArray<FString> CompletedQuests;

    /** Missões ativas */
    UPROPERTY(VisibleAnywhere, Category = "World")
    TArray<FString> ActiveQuests;

    // ================== CONFIGURAÇÕES DO JOGADOR ==================
    
    /** Volume master */
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    float MasterVolume;

    /** Volume de música */
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    float MusicVolume;

    /** Volume de efeitos sonoros */
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    float SFXVolume;

    /** Sensibilidade do rato */
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    float MouseSensitivity;

    /** Dificuldade do jogo */
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    int32 GameDifficulty;

    // ================== FUNÇÕES AUXILIARES ==================
    
    /**
     * Valida se o save é compatível com a versão atual
     * @return true se compatível
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    bool IsCompatibleVersion() const;

    /**
     * Obtém uma descrição formatada do save
     * @return String com informações do save
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    FString GetSaveDescription() const;

    /**
     * Reseta todos os dados para valores padrão
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    void ResetToDefaults();
};