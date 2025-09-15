// Copyright Nassau Gone Wild. All Rights Reserved.
// Implementação do sistema de Save/Load

#include "NassauSaveGame.h"
#include "Engine/Engine.h"

// Versão atual do sistema de save
#define CURRENT_SAVE_VERSION 1

// ================== CONSTRUTOR ==================
UNassauSaveGame::UNassauSaveGame()
{
    // Inicializar valores padrão
    ResetToDefaults();
    
    // Definir versão do save
    SaveVersion = CURRENT_SAVE_VERSION;
    
    // Slot padrão
    SaveSlotName = "NassauSave";
    UserIndex = 0;
}

// ================== FUNÇÕES AUXILIARES ==================
bool UNassauSaveGame::IsCompatibleVersion() const
{
    // Por agora, apenas aceita a versão atual
    // No futuro, pode ter lógica de migração
    return SaveVersion == CURRENT_SAVE_VERSION;
}

FString UNassauSaveGame::GetSaveDescription() const
{
    // Formatar tempo de jogo
    int32 Hours = FMath::FloorToInt(PlayTime / 3600.0f);
    int32 Minutes = FMath::FloorToInt((PlayTime - (Hours * 3600)) / 60.0f);
    int32 Seconds = FMath::FloorToInt(PlayTime - (Hours * 3600) - (Minutes * 60));
    
    // Criar descrição
    FString Description = FString::Printf(
        TEXT("Slot: %s\n")
        TEXT("Level: %d (XP: %d)\n")
        TEXT("Vida: %.0f/%.0f\n")
        TEXT("Tempo: %02d:%02d:%02d\n")
        TEXT("Data: %s\n")
        TEXT("Mapa: %s"),
        *SaveSlotName,
        SavedLevel, SavedExperience,
        SavedHealth, SavedMaxHealth,
        Hours, Minutes, Seconds,
        *SaveDateTime.ToString(TEXT("%d/%m/%Y %H:%M")),
        *CurrentMapName
    );
    
    return Description;
}

void UNassauSaveGame::ResetToDefaults()
{
    // ===== METADATA =====
    SaveDateTime = FDateTime::Now();
    PlayTime = 0.0f;
    
    // ===== DADOS DO PERSONAGEM =====
    PlayerLocation = FVector::ZeroVector;
    PlayerRotation = FRotator::ZeroRotator;
    SavedHealth = 100.0f;
    SavedMaxHealth = 100.0f;
    SavedStamina = 100.0f;
    SavedMaxStamina = 100.0f;
    SavedHunger = 100.0f;
    SavedThirst = 100.0f;
    SavedExperience = 0;
    SavedLevel = 1;
    
    // ===== INVENTÁRIO =====
    SavedInventoryItems.Empty();
    SavedInventoryWeight = 0.0f;
    EquippedItems.Empty();
    
    // ===== MUNDO =====
    CurrentMapName = "MainMap";
    UnlockedCheckpoints.Empty();
    CompletedQuests.Empty();
    ActiveQuests.Empty();
    
    // ===== CONFIGURAÇÕES =====
    MasterVolume = 1.0f;
    MusicVolume = 0.7f;
    SFXVolume = 0.8f;
    MouseSensitivity = 1.0f;
    GameDifficulty = 1; // 0=Fácil, 1=Normal, 2=Difícil
    
    UE_LOG(LogTemp, Warning, TEXT("Save data reset to defaults"));
}