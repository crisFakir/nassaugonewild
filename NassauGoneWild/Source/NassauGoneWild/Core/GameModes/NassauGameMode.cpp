// Copyright Nassau Gone Wild. All Rights Reserved.
// Implementação do Game Mode principal

#include "NassauGameMode.h"
#include "../Character/NassauCharacter.h"
#include "../SaveSystem/NassauSaveGame.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

// ================== CONSTRUTOR ==================
ANassauGameMode::ANassauGameMode()
{
    // Definir a classe padrão do pawn
    // Isto deve ser configurado no Blueprint derivado desta classe
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/Blueprints/Character/BP_NassauCharacter"));
    if (PlayerPawnBPClass.Class != nullptr)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }

    // Configurações iniciais do game mode
    PrimaryActorTick.bCanEverTick = false;
}

// ================== BEGIN PLAY ==================
void ANassauGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Configurar definições do jogo
    SetupGameSettings();

    // Obter referência ao personagem do jogador
    CachePlayerCharacter();

    // Criar e mostrar o HUD
    ShowPlayerHUD();

    // Log de inicialização
    UE_LOG(LogTemp, Warning, TEXT("Nassau Game Mode: Iniciado com sucesso"));

    // Verificar se existe um save anterior
    if (DoesSaveExist(DefaultSaveSlot))
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, 
                TEXT("Save encontrado! Pressione L para carregar"));
        }
    }
}

// ================== FUNÇÕES DE UI ==================
void ANassauGameMode::ShowPlayerHUD()
{
    // Verificar se temos uma classe de HUD definida
    if (PlayerHUDClass)
    {
        // Obter o player controller
        APlayerController* PC = GetWorld()->GetFirstPlayerController();
        if (PC)
        {
            // Criar o widget do HUD
            CurrentHUD = CreateWidget<UUserWidget>(PC, PlayerHUDClass);
            if (CurrentHUD)
            {
                // Adicionar ao viewport
                CurrentHUD->AddToViewport();
                
                UE_LOG(LogTemp, Warning, TEXT("HUD criado e adicionado ao viewport"));
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Falha ao criar widget do HUD"));
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("PlayerHUDClass não definida no GameMode"));
    }
}

void ANassauGameMode::HidePlayerHUD()
{
    if (CurrentHUD)
    {
        CurrentHUD->RemoveFromViewport();
    }
}

void ANassauGameMode::TogglePauseMenu()
{
    // TODO: Implementar menu de pausa
    // Por agora, apenas pausa/despausa o jogo
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (PC)
    {
        bool bIsPaused = PC->IsPaused();
        PC->SetPause(!bIsPaused);
        
        if (GEngine)
        {
            FString PauseText = bIsPaused ? TEXT("Jogo Despausado") : TEXT("Jogo Pausado");
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, PauseText);
        }
    }
}

// ================== SISTEMA DE SAVE/LOAD ==================
bool ANassauGameMode::SaveGame(const FString& SlotName)
{
    // Usar slot padrão se não foi especificado
    FString SaveSlot = SlotName.IsEmpty() ? DefaultSaveSlot : SlotName;

    // Criar objeto de save
    UNassauSaveGame* SaveGameInstance = Cast<UNassauSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UNassauSaveGame::StaticClass()));
    
    if (!SaveGameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("Falha ao criar objeto de save"));
        return false;
    }

    // Garantir que temos referência ao personagem
    if (!PlayerCharacter)
    {
        CachePlayerCharacter();
    }

    if (PlayerCharacter)
    {
        // ===== GUARDAR DADOS DO PERSONAGEM =====
        
        // Posição e rotação
        SaveGameInstance->PlayerLocation = PlayerCharacter->GetActorLocation();
        SaveGameInstance->PlayerRotation = PlayerCharacter->GetActorRotation();
        
        // Stats de metabolismo
        SaveGameInstance->SavedHealth = PlayerCharacter->Health;
        SaveGameInstance->SavedStamina = PlayerCharacter->Stamina;
        SaveGameInstance->SavedHunger = PlayerCharacter->Hunger;
        SaveGameInstance->SavedThirst = PlayerCharacter->Thirst;
        
        // Metadata
        SaveGameInstance->SaveSlotName = SaveSlot;
        SaveGameInstance->SaveDateTime = FDateTime::Now();
        SaveGameInstance->PlayTime = GetWorld()->GetTimeSeconds();
        
        // ===== GUARDAR PARA DISCO =====
        bool bSuccess = UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveSlot, 0);
        
        if (bSuccess)
        {
            UE_LOG(LogTemp, Warning, TEXT("Jogo guardado com sucesso no slot: %s"), *SaveSlot);
            
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, 
                    FString::Printf(TEXT("Jogo Guardado! [%s]"), *SaveSlot));
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Falha ao guardar jogo no slot: %s"), *SaveSlot);
        }
        
        return bSuccess;
    }
    
    return false;
}

bool ANassauGameMode::LoadGame(const FString& SlotName)
{
    // Usar slot padrão se não foi especificado
    FString SaveSlot = SlotName.IsEmpty() ? DefaultSaveSlot : SlotName;

    // Verificar se o save existe
    if (!DoesSaveExist(SaveSlot))
    {
        UE_LOG(LogTemp, Warning, TEXT("Save não existe no slot: %s"), *SaveSlot);
        return false;
    }

    // Carregar o save
    UNassauSaveGame* LoadedGame = Cast<UNassauSaveGame>(
        UGameplayStatics::LoadGameFromSlot(SaveSlot, 0));
    
    if (!LoadedGame)
    {
        UE_LOG(LogTemp, Error, TEXT("Falha ao carregar save do slot: %s"), *SaveSlot);
        return false;
    }

    // Garantir que temos referência ao personagem
    if (!PlayerCharacter)
    {
        CachePlayerCharacter();
    }

    if (PlayerCharacter)
    {
        // ===== RESTAURAR DADOS DO PERSONAGEM =====
        
        // Posição e rotação
        PlayerCharacter->SetActorLocation(LoadedGame->PlayerLocation);
        PlayerCharacter->SetActorRotation(LoadedGame->PlayerRotation);
        
        // Stats de metabolismo
        PlayerCharacter->Health = LoadedGame->SavedHealth;
        PlayerCharacter->Stamina = LoadedGame->SavedStamina;
        PlayerCharacter->Hunger = LoadedGame->SavedHunger;
        PlayerCharacter->Thirst = LoadedGame->SavedThirst;
        
        // Log de sucesso
        UE_LOG(LogTemp, Warning, TEXT("Jogo carregado com sucesso do slot: %s"), *SaveSlot);
        
        if (GEngine)
        {
            FString LoadInfo = FString::Printf(
                TEXT("Jogo Carregado! [%s]\nTempo de Jogo: %.1f segundos\nData: %s"),
                *SaveSlot,
                LoadedGame->PlayTime,
                *LoadedGame->SaveDateTime.ToString()
            );
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, LoadInfo);
        }
        
        return true;
    }
    
    return false;
}

bool ANassauGameMode::DoesSaveExist(const FString& SlotName) const
{
    return UGameplayStatics::DoesSaveGameExist(SlotName, 0);
}

bool ANassauGameMode::DeleteSave(const FString& SlotName)
{
    if (DoesSaveExist(SlotName))
    {
        bool bSuccess = UGameplayStatics::DeleteGameInSlot(SlotName, 0);
        
        if (bSuccess)
        {
            UE_LOG(LogTemp, Warning, TEXT("Save eliminado: %s"), *SlotName);
            
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Orange, 
                    FString::Printf(TEXT("Save Eliminado: %s"), *SlotName));
            }
        }
        
        return bSuccess;
    }
    
    return false;
}

// ================== FUNÇÕES AUXILIARES ==================
void ANassauGameMode::CachePlayerCharacter()
{
    // Obter o pawn do primeiro jogador
    if (GetWorld())
    {
        APlayerController* PC = GetWorld()->GetFirstPlayerController();
        if (PC)
        {
            APawn* Pawn = PC->GetPawn();
            if (Pawn)
            {
                PlayerCharacter = Cast<ANassauCharacter>(Pawn);
                
                if (PlayerCharacter)
                {
                    UE_LOG(LogTemp, Warning, TEXT("Personagem do jogador cached com sucesso"));
                }
            }
        }
    }
}

void ANassauGameMode::SetupGameSettings()
{
    // Configurar definições globais do jogo
    
    // Desativar motion blur para melhor clareza
    if (GEngine)
    {
        GEngine->Exec(GetWorld(), TEXT("r.MotionBlur.Amount 0"));
    }
    
    // Configurar qualidade das sombras
    if (GEngine)
    {
        GEngine->Exec(GetWorld(), TEXT("r.Shadow.CSM.MaxCascades 4"));
    }
    
    // Ativar Lumen se disponível
    if (GEngine)
    {
        GEngine->Exec(GetWorld(), TEXT("r.Lumen.Reflections.Allow 1"));
        GEngine->Exec(GetWorld(), TEXT("r.Lumen.DiffuseIndirect.Allow 1"));
    }
}