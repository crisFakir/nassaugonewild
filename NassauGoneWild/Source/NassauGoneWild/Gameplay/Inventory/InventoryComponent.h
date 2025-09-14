// Copyright Nassau Gone Wild. All Rights Reserved.
// Componente de inventário para gestão de items

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

// Forward declarations
class AItemBase;

/**
 * Delegate para notificar mudanças no inventário
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryChanged, UInventoryComponent*, Inventory);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemAdded, AItemBase*, Item, int32, Quantity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemRemoved, AItemBase*, Item, int32, Quantity);

/**
 * UInventoryComponent
 * 
 * Componente responsável por:
 * - Gestão de items
 * - Sistema de peso
 * - Organização de slots
 * - Integração com UI
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class NASSAUGONEWILD_API UInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    // ================== CONSTRUTOR ==================
    UInventoryComponent();

    // ================== PROPRIEDADES DO INVENTÁRIO ==================
    
    /** Número máximo de slots no inventário */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = "10", ClampMax = "100"))
    int32 MaxSlots = 30;

    /** Peso máximo que o inventário pode carregar */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory", meta = (ClampMin = "50.0", ClampMax = "500.0"))
    float MaxWeight = 100.0f;

    /** Peso atual do inventário */
    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    float CurrentWeight = 0.0f;

    /** Array de items no inventário */
    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    TArray<AItemBase*> Items;

    /** Permite items stackable (empilháveis) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    bool bAllowStacking = true;

    /** Permite auto-organização do inventário */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    bool bAutoSort = false;

    // ================== DELEGATES ==================
    
    /** Chamado quando o inventário muda */
    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnInventoryChanged OnInventoryChanged;

    /** Chamado quando um item é adicionado */
    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnItemAdded OnItemAdded;

    /** Chamado quando um item é removido */
    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnItemRemoved OnItemRemoved;

protected:
    // ================== CICLO DE VIDA ==================
    virtual void BeginPlay() override;

public:
    // ================== FUNÇÕES PRINCIPAIS ==================
    
    /**
     * Adiciona um item ao inventário
     * @param Item Item a adicionar
     * @param Quantity Quantidade a adicionar
     * @return true se adicionado com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool AddItem(AItemBase* Item, int32 Quantity = 1);

    /**
     * Remove um item do inventário
     * @param Item Item a remover
     * @param Quantity Quantidade a remover
     * @return true se removido com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool RemoveItem(AItemBase* Item, int32 Quantity = 1);

    /**
     * Remove item de um slot específico
     * @param SlotIndex Índice do slot
     * @return true se removido com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool RemoveItemAtIndex(int32 SlotIndex);

    /**
     * Move item de um slot para outro
     * @param FromIndex Slot de origem
     * @param ToIndex Slot de destino
     * @return true se movido com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool MoveItem(int32 FromIndex, int32 ToIndex);

    /**
     * Troca dois items de posição
     * @param IndexA Primeiro slot
     * @param IndexB Segundo slot
     * @return true se trocado com sucesso
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool SwapItems(int32 IndexA, int32 IndexB);

    // ================== FUNÇÕES DE CONSULTA ==================
    
    /**
     * Verifica se há espaço para um item
     * @param Item Item a verificar
     * @param Quantity Quantidade a verificar
     * @return true se há espaço
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool HasSpaceForItem(AItemBase* Item, int32 Quantity = 1) const;

    /**
     * Verifica se o inventário contém um item
     * @param Item Item a procurar
     * @return true se contém o item
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool ContainsItem(AItemBase* Item) const;

    /**
     * Obtém a quantidade de um item específico
     * @param Item Item a contar
     * @return Quantidade total do item
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    int32 GetItemCount(AItemBase* Item) const;

    /**
     * Obtém item num slot específico
     * @param SlotIndex Índice do slot
     * @return Item no slot (nullptr se vazio)
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    AItemBase* GetItemAtIndex(int32 SlotIndex) const;

    /**
     * Procura o primeiro slot vazio
     * @return Índice do slot vazio (-1 se cheio)
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    int32 FindEmptySlot() const;

    /**
     * Conta slots vazios disponíveis
     * @return Número de slots vazios
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    int32 GetEmptySlotCount() const;

    // ================== FUNÇÕES DE GESTÃO ==================
    
    /**
     * Limpa todo o inventário
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void ClearInventory();

    /**
     * Organiza o inventário (agrupa items stackable)
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void SortInventory();

    /**
     * Recalcula o peso total do inventário
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void RecalculateWeight();

    /**
     * Verifica se o inventário está cheio
     * @return true se cheio
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool IsFull() const;

    /**
     * Verifica se o inventário está vazio
     * @return true se vazio
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    bool IsEmpty() const;

    /**
     * Obtém percentagem de peso usado
     * @return Percentagem (0-100)
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    float GetWeightPercentage() const;

    /**
     * Obtém percentagem de slots usados
     * @return Percentagem (0-100)
     */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    float GetSlotsPercentage() const;

private:
    // ================== FUNÇÕES INTERNAS ==================
    
    /** Notifica listeners de mudanças no inventário */
    void BroadcastInventoryChanged();

    /** Valida índice de slot */
    bool IsValidIndex(int32 Index) const;

    /** Tenta empilhar item com existentes */
    bool TryStackItem(AItemBase* Item, int32& RemainingQuantity);
};