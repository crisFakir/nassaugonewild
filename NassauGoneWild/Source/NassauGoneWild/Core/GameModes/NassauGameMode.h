// Copyright Nassau Gone Wild. All Rights Reserved.
// Game Mode principal que gere o estado do jogo

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NassauGameMode.generated.h"

// Forward declarations
class ANassauCharacter;
class UUserWidget;

/**
 * ANassauGameMode
 * 
 * Game Mode principal responsável por:
 * - Gestão do HUD
 * - Sistema de Save/Load
 * - Regras do jogo
 * - Spawn de jogadores
 */
UCLASS()
class NASSAUGONEWILD_API ANassauGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    // ================== CONSTRUTOR ==================
    ANassauGameMode();

protected:
    // ================== CICLO DE VIDA ==================
    
    /** Chamado quando o jogo começa */
    virtual void BeginPlay() override;

    // ================== HUD ==================
    
    /** Classe do Widget Blueprint para o HUD do jogador */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> PlayerHUDClass;

    /** Referência ao widget HUD atual */
    UPROPERTY()
    UUserWidget* CurrentHUD;

    // ================== SAVE/LOAD SYSTEM ==================
    
    /** Nome do slot de save padrão */
    UPROPERTY(EditDefaultsOnly, Category = "Save System")
    FString DefaultSaveSlot = "NassauSave";

    /** Referência ao personagem do jogador atual */
    UPROPERTY()
    ANassauCharacter* PlayerCharacter;

public:
    // ================== FUNÇÕES DE SAVE/LOAD ==================
    
    /**
     * Guarda o estado atual do jogo
     * @param SlotName Nome do slot para guardar (opcional)
     * @return true se guardou com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    bool SaveGame(const FString& SlotName = "");

    /**
     * Carrega um jogo guardado
     * @param SlotName Nome do slot para carregar (opcional)
     * @return true se carregou com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    bool LoadGame(const FString& SlotName = "");

    /**
     * Verifica se existe um save
     * @param SlotName Nome do slot para verificar
     * @return true se o save existe
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    bool DoesSaveExist(const FString& SlotName) const;

    /**
     * Elimina um save
     * @param SlotName Nome do slot para eliminar
     * @return true se eliminou com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Save System")
    bool DeleteSave(const FString& SlotName);

    // ================== FUNÇÕES DE UI ==================
    
    /**
     * Cria e mostra o HUD do jogador
     */
    UFUNCTION(BlueprintCallable, Category = "UI")
    void ShowPlayerHUD();

    /**
     * Esconde o HUD do jogador
     */
    UFUNCTION(BlueprintCallable, Category = "UI")
    void HidePlayerHUD();

    /**
     * Toggle do menu de pausa
     */
    UFUNCTION(BlueprintCallable, Category = "UI")
    void TogglePauseMenu();

private:
    // ================== FUNÇÕES AUXILIARES ==================
    
    /** Obtém referência ao personagem do jogador */
    void CachePlayerCharacter();

    /** Configura as definições iniciais do jogo */
    void SetupGameSettings();
};