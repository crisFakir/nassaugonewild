// Copyright Nassau Gone Wild. All Rights Reserved.
// Classe base para todos os items do jogo

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemBase.generated.h"

/**
 * Enum para categorias de items
 */
UENUM(BlueprintType)
enum class EItemCategory : uint8
{
    None        UMETA(DisplayName = "Nenhuma"),
    Weapon      UMETA(DisplayName = "Arma"),
    Armor       UMETA(DisplayName = "Armadura"),
    Consumable  UMETA(DisplayName = "Consumível"),
    Resource    UMETA(DisplayName = "Recurso"),
    Quest       UMETA(DisplayName = "Missão"),
    Treasure    UMETA(DisplayName = "Tesouro"),
    Tool        UMETA(DisplayName = "Ferramenta")
};

/**
 * Enum para raridade dos items
 */
UENUM(BlueprintType)
enum class EItemRarity : uint8
{
    Common      UMETA(DisplayName = "Comum"),
    Uncommon    UMETA(DisplayName = "Incomum"),
    Rare        UMETA(DisplayName = "Raro"),
    Epic        UMETA(DisplayName = "Épico"),
    Legendary   UMETA(DisplayName = "Lendário")
};

/**
 * AItemBase
 * 
 * Classe base para todos os items do jogo
 * Implementa conceitos de Objetos e Referências e Spawning de Atores
 * conforme Estado da Arte
 */
UCLASS(Abstract, Blueprintable)
class NASSAUGONEWILD_API AItemBase : public AActor
{
    GENERATED_BODY()

public:
    // ================== CONSTRUTOR ==================
    AItemBase();

protected:
    // ================== COMPONENTES ==================
    
    /** Mesh do item no mundo */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* ItemMesh;

    /** Componente de colisão para pickup */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USphereComponent* PickupCollision;

    // ================== PROPRIEDADES DO ITEM ==================
    
    /** Nome do item */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    FString ItemName = "Item";

    /** Descrição do item */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties", meta = (MultiLine = true))
    FString ItemDescription = "Descrição do item";

    /** Categoria do item */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    EItemCategory ItemCategory = EItemCategory::None;

    /** Raridade do item */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    EItemRarity ItemRarity = EItemRarity::Common;

    /** Peso do item (afeta capacidade de carga) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties", meta = (ClampMin = "0.1", ClampMax = "100.0"))
    float Weight = 1.0f;

    /** Valor base do item (para compra/venda) */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties", meta = (ClampMin = "0"))
    int32 BaseValue = 10;

    /** Quantidade atual (para items stackable) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Properties", meta = (ClampMin = "1"))
    int32 Quantity = 1;

    /** Se o item pode ser empilhado */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    bool bIsStackable = true;

    /** Tamanho máximo da pilha */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties", meta = (ClampMin = "1", ClampMax = "999"))
    int32 MaxStackSize = 99;

    /** Se o item pode ser usado */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    bool bIsUsable = false;

    /** Se o item pode ser equipado */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    bool bIsEquippable = false;

    /** Se o item pode ser dropado */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    bool bIsDroppable = true;

    /** Se o item pode ser destruído */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Properties")
    bool bIsDestroyable = true;

    // ================== PROPRIEDADES VISUAIS ==================
    
    /** Ícone do item para UI */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Visuals")
    class UTexture2D* ItemIcon;

    /** Mesh para preview no inventário */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item Visuals")
    class UStaticMesh* PreviewMesh;

    /** Cor da raridade para UI */
    UPROPERTY(BlueprintReadOnly, Category = "Item Visuals")
    FLinearColor RarityColor;

protected:
    // ================== CICLO DE VIDA ==================
    virtual void BeginPlay() override;

public:
    // ================== FUNÇÕES DE INTERAÇÃO ==================
    
    /**
     * Chamado quando o item é usado
     * @param User Ator que usou o item
     * @return true se usado com sucesso
     */
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Item")
    bool UseItem(AActor* User);
    virtual bool UseItem_Implementation(AActor* User);

    /**
     * Chamado quando o item é equipado
     * @param User Ator que equipou o item
     * @return true se equipado com sucesso
     */
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Item")
    bool EquipItem(AActor* User);
    virtual bool EquipItem_Implementation(AActor* User);

    /**
     * Chamado quando o item é desequipado
     * @param User Ator que desequipou o item
     * @return true se desequipado com sucesso
     */
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Item")
    bool UnequipItem(AActor* User);
    virtual bool UnequipItem_Implementation(AActor* User);

    /**
     * Chamado quando o item é apanhado
     * @param Collector Ator que apanhou o item
     */
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Item")
    void OnPickup(AActor* Collector);
    virtual void OnPickup_Implementation(AActor* Collector);

    /**
     * Chamado quando o item é dropado
     * @param Dropper Ator que dropou o item
     */
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Item")
    void OnDrop(AActor* Dropper);
    virtual void OnDrop_Implementation(AActor* Dropper);

    // ================== GETTERS ==================
    
    UFUNCTION(BlueprintCallable, Category = "Item")
    FString GetItemName() const { return ItemName; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    FString GetItemDescription() const { return ItemDescription; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    EItemCategory GetItemCategory() const { return ItemCategory; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    EItemRarity GetItemRarity() const { return ItemRarity; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    float GetWeight() const { return Weight; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    int32 GetBaseValue() const { return BaseValue; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    int32 GetQuantity() const { return Quantity; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    bool IsStackable() const { return bIsStackable; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    int32 GetMaxStackSize() const { return MaxStackSize; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    bool IsUsable() const { return bIsUsable; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    bool IsEquippable() const { return bIsEquippable; }

    UFUNCTION(BlueprintCallable, Category = "Item")
    UTexture2D* GetItemIcon() const { return ItemIcon; }

    // ================== SETTERS ==================
    
    UFUNCTION(BlueprintCallable, Category = "Item")
    void SetQuantity(int32 NewQuantity);

    UFUNCTION(BlueprintCallable, Category = "Item")
    void AddQuantity(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Item")
    void RemoveQuantity(int32 Amount);

private:
    // ================== FUNÇÕES AUXILIARES ==================
    
    /** Define a cor baseada na raridade */
    void SetRarityColor();

    /** Configura a física do item quando dropado */
    void SetupPhysics();

protected:
    // ================== EVENTOS DE COLISÃO ==================
    
    /** Chamado quando algo entra na área de pickup */
    UFUNCTION()
    void OnPickupBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
        AActor* OtherActor, 
        UPrimitiveComponent* OtherComp, 
        int32 OtherBodyIndex, 
        bool bFromSweep, 
        const FHitResult& SweepResult);
};