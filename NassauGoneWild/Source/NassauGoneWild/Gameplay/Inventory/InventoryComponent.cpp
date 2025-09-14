// Copyright Nassau Gone Wild. All Rights Reserved.
// Implementação do componente de inventário

#include "InventoryComponent.h"
#include "ItemBase.h"
#include "Engine/Engine.h"
#include "Algo/Sort.h"

// ================== CONSTRUTOR ==================
UInventoryComponent::UInventoryComponent()
{
    // Este componente não precisa de tick
    PrimaryComponentTick.bCanEverTick = false;

    // Inicializar array de items com slots vazios
    Items.SetNum(MaxSlots);
    for (int32 i = 0; i < MaxSlots; i++)
    {
        Items[i] = nullptr;
    }
}

// ================== BEGIN PLAY ==================
void UInventoryComponent::BeginPlay()
{
    Super::BeginPlay();

    // Garantir que o array tem o tamanho correto
    if (Items.Num() != MaxSlots)
    {
        Items.SetNum(MaxSlots);
    }

    // Log de inicialização
    UE_LOG(LogTemp, Warning, TEXT("Inventário inicializado com %d slots e peso máximo de %.1f"), 
        MaxSlots, MaxWeight);
}

// ================== FUNÇÕES PRINCIPAIS ==================
bool UInventoryComponent::AddItem(AItemBase* Item, int32 Quantity)
{
    // Validar input
    if (!Item || Quantity <= 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("AddItem: Item inválido ou quantidade <= 0"));
        return false;
    }

    // Verificar se há espaço (peso e slots)
    if (!HasSpaceForItem(Item, Quantity))
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, 
                TEXT("Inventário cheio ou demasiado pesado!"));
        }
        return false;
    }

    int32 RemainingQuantity = Quantity;

    // Se o item é stackable, tentar empilhar primeiro
    if (bAllowStacking && Item->IsStackable())
    {
        TryStackItem(Item, RemainingQuantity);
    }

    // Adicionar items restantes em novos slots
    while (RemainingQuantity > 0)
    {
        int32 EmptySlot = FindEmptySlot();
        if (EmptySlot == -1)
        {
            // Não há mais slots vazios
            break;
        }

        // Criar nova instância do item para este slot
        AItemBase* NewItem = DuplicateObject(Item, this);
        
        // Calcular quantidade para este slot
        int32 QuantityToAdd = FMath::Min(RemainingQuantity, Item->GetMaxStackSize());
        NewItem->SetQuantity(QuantityToAdd);

        // Adicionar ao slot
        Items[EmptySlot] = NewItem;
        RemainingQuantity -= QuantityToAdd;

        // Log
        UE_LOG(LogTemp, Warning, TEXT("Item %s x%d adicionado ao slot %d"), 
            *Item->GetItemName(), QuantityToAdd, EmptySlot);
    }

    // Recalcular peso
    RecalculateWeight();

    // Notificar mudança
    int32 AddedQuantity = Quantity - RemainingQuantity;
    if (AddedQuantity > 0)
    {
        OnItemAdded.Broadcast(Item, AddedQuantity);
        BroadcastInventoryChanged();
        
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, 
                FString::Printf(TEXT("Adicionado: %s x%d"), *Item->GetItemName(), AddedQuantity));
        }
        
        return true;
    }

    return false;
}

bool UInventoryComponent::RemoveItem(AItemBase* Item, int32 Quantity)
{
    if (!Item || Quantity <= 0)
    {
        return false;
    }

    int32 RemainingToRemove = Quantity;
    TArray<int32> SlotsToRemove;

    // Procurar o item em todos os slots
    for (int32 i = 0; i < Items.Num(); i++)
    {
        if (Items[i] && Items[i]->GetClass() == Item->GetClass())
        {
            int32 ItemQuantity = Items[i]->GetQuantity();
            
            if (ItemQuantity <= RemainingToRemove)
            {
                // Remover todo o stack
                RemainingToRemove -= ItemQuantity;
                SlotsToRemove.Add(i);
                
                if (RemainingToRemove == 0)
                {
                    break;
                }
            }
            else
            {
                // Remover parcialmente
                Items[i]->SetQuantity(ItemQuantity - RemainingToRemove);
                RemainingToRemove = 0;
                break;
            }
        }
    }

    // Remover slots marcados
    for (int32 SlotIndex : SlotsToRemove)
    {
        Items[SlotIndex] = nullptr;
    }

    // Recalcular peso
    RecalculateWeight();

    // Notificar mudança
    int32 RemovedQuantity = Quantity - RemainingToRemove;
    if (RemovedQuantity > 0)
    {
        OnItemRemoved.Broadcast(Item, RemovedQuantity);
        BroadcastInventoryChanged();
        
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Orange, 
                FString::Printf(TEXT("Removido: %s x%d"), *Item->GetItemName(), RemovedQuantity));
        }
        
        return true;
    }

    return false;
}

bool UInventoryComponent::RemoveItemAtIndex(int32 SlotIndex)
{
    if (!IsValidIndex(SlotIndex) || !Items[SlotIndex])
    {
        return false;
    }

    AItemBase* ItemToRemove = Items[SlotIndex];
    int32 Quantity = ItemToRemove->GetQuantity();

    Items[SlotIndex] = nullptr;

    RecalculateWeight();
    OnItemRemoved.Broadcast(ItemToRemove, Quantity);
    BroadcastInventoryChanged();

    return true;
}

bool UInventoryComponent::MoveItem(int32 FromIndex, int32 ToIndex)
{
    if (!IsValidIndex(FromIndex) || !IsValidIndex(ToIndex))
    {
        return false;
    }

    if (FromIndex == ToIndex)
    {
        return true; // Já está na posição correta
    }

    // Se o destino está vazio, mover simplesmente
    if (!Items[ToIndex])
    {
        Items[ToIndex] = Items[FromIndex];
        Items[FromIndex] = nullptr;
        BroadcastInventoryChanged();
        return true;
    }

    // Se ambos têm items, trocar
    return SwapItems(FromIndex, ToIndex);
}

bool UInventoryComponent::SwapItems(int32 IndexA, int32 IndexB)
{
    if (!IsValidIndex(IndexA) || !IsValidIndex(IndexB))
    {
        return false;
    }

    // Trocar items
    AItemBase* TempItem = Items[IndexA];
    Items[IndexA] = Items[IndexB];
    Items[IndexB] = TempItem;

    BroadcastInventoryChanged();
    return true;
}

// ================== FUNÇÕES DE CONSULTA ==================
bool UInventoryComponent::HasSpaceForItem(AItemBase* Item, int32 Quantity) const
{
    if (!Item)
    {
        return false;
    }

    // Verificar peso
    float ItemTotalWeight = Item->GetWeight() * Quantity;
    if (CurrentWeight + ItemTotalWeight > MaxWeight)
    {
        return false;
    }

    // Se é stackable, verificar se pode empilhar
    if (bAllowStacking && Item->IsStackable())
    {
        int32 AvailableSpace = 0;

        // Verificar espaço em stacks existentes
        for (const AItemBase* ExistingItem : Items)
        {
            if (ExistingItem && ExistingItem->GetClass() == Item->GetClass())
            {
                int32 RemainingStack = Item->GetMaxStackSize() - ExistingItem->GetQuantity();
                AvailableSpace += RemainingStack;
            }
        }

        // Adicionar slots vazios
        int32 EmptySlots = GetEmptySlotCount();
        AvailableSpace += EmptySlots * Item->GetMaxStackSize();

        return AvailableSpace >= Quantity;
    }
    else
    {
        // Items não-stackable precisam de slots individuais
        return GetEmptySlotCount() >= Quantity;
    }
}

bool UInventoryComponent::ContainsItem(AItemBase* Item) const
{
    if (!Item)
    {
        return false;
    }

    for (const AItemBase* ExistingItem : Items)
    {
        if (ExistingItem && ExistingItem->GetClass() == Item->GetClass())
        {
            return true;
        }
    }

    return false;
}

int32 UInventoryComponent::GetItemCount(AItemBase* Item) const
{
    if (!Item)
    {
        return 0;
    }

    int32 TotalCount = 0;

    for (const AItemBase* ExistingItem : Items)
    {
        if (ExistingItem && ExistingItem->GetClass() == Item->GetClass())
        {
            TotalCount += ExistingItem->GetQuantity();
        }
    }

    return TotalCount;
}

AItemBase* UInventoryComponent::GetItemAtIndex(int32 SlotIndex) const
{
    if (IsValidIndex(SlotIndex))
    {
        return Items[SlotIndex];
    }

    return nullptr;
}

int32 UInventoryComponent::FindEmptySlot() const
{
    for (int32 i = 0; i < Items.Num(); i++)
    {
        if (!Items[i])
        {
            return i;
        }
    }

    return -1; // Inventário cheio
}

int32 UInventoryComponent::GetEmptySlotCount() const
{
    int32 EmptyCount = 0;

    for (const AItemBase* Item : Items)
    {
        if (!Item)
        {
            EmptyCount++;
        }
    }

    return EmptyCount;
}

// ================== FUNÇÕES DE GESTÃO ==================
void UInventoryComponent::ClearInventory()
{
    for (int32 i = 0; i < Items.Num(); i++)
    {
        Items[i] = nullptr;
    }

    CurrentWeight = 0.0f;
    BroadcastInventoryChanged();

    UE_LOG(LogTemp, Warning, TEXT("Inventário limpo"));
}

void UInventoryComponent::SortInventory()
{
    // Implementação básica de organização
    // Agrupa items do mesmo tipo e move vazios para o fim
    
    TArray<AItemBase*> SortedItems;
    SortedItems.Reserve(MaxSlots);

    // Primeiro, adicionar todos os items não-nulos
    for (AItemBase* Item : Items)
    {
        if (Item)
        {
            SortedItems.Add(Item);
        }
    }

    // Ordenar por tipo/nome
    SortedItems.Sort([](const AItemBase& A, const AItemBase& B)
    {
        return A.GetItemName() < B.GetItemName();
    });

    // Preencher com nulls no fim
    while (SortedItems.Num() < MaxSlots)
    {
        SortedItems.Add(nullptr);
    }

    Items = SortedItems;
    BroadcastInventoryChanged();

    UE_LOG(LogTemp, Warning, TEXT("Inventário organizado"));
}

void UInventoryComponent::RecalculateWeight()
{
    CurrentWeight = 0.0f;

    for (const AItemBase* Item : Items)
    {
        if (Item)
        {
            CurrentWeight += Item->GetWeight() * Item->GetQuantity();
        }
    }

    UE_LOG(LogTemp, Verbose, TEXT("Peso recalculado: %.1f/%.1f"), CurrentWeight, MaxWeight);
}

bool UInventoryComponent::IsFull() const
{
    return GetEmptySlotCount() == 0;
}

bool UInventoryComponent::IsEmpty() const
{
    return GetEmptySlotCount() == MaxSlots;
}

float UInventoryComponent::GetWeightPercentage() const
{
    if (MaxWeight <= 0)
    {
        return 0.0f;
    }

    return (CurrentWeight / MaxWeight) * 100.0f;
}

float UInventoryComponent::GetSlotsPercentage() const
{
    if (MaxSlots <= 0)
    {
        return 0.0f;
    }

    int32 UsedSlots = MaxSlots - GetEmptySlotCount();
    return (static_cast<float>(UsedSlots) / static_cast<float>(MaxSlots)) * 100.0f;
}

// ================== FUNÇÕES INTERNAS ==================
void UInventoryComponent::BroadcastInventoryChanged()
{
    OnInventoryChanged.Broadcast(this);
}

bool UInventoryComponent::IsValidIndex(int32 Index) const
{
    return Index >= 0 && Index < Items.Num();
}

bool UInventoryComponent::TryStackItem(AItemBase* Item, int32& RemainingQuantity)
{
    if (!Item || !Item->IsStackable())
    {
        return false;
    }

    for (AItemBase* ExistingItem : Items)
    {
        if (ExistingItem && ExistingItem->GetClass() == Item->GetClass())
        {
            int32 CurrentQuantity = ExistingItem->GetQuantity();
            int32 MaxStack = Item->GetMaxStackSize();
            int32 AvailableSpace = MaxStack - CurrentQuantity;

            if (AvailableSpace > 0)
            {
                int32 QuantityToAdd = FMath::Min(AvailableSpace, RemainingQuantity);
                ExistingItem->SetQuantity(CurrentQuantity + QuantityToAdd);
                RemainingQuantity -= QuantityToAdd;

                if (RemainingQuantity == 0)
                {
                    return true;
                }
            }
        }
    }

    return RemainingQuantity == 0;
}