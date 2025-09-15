// Copyright Nassau Gone Wild. All Rights Reserved.
// Implementação da classe base de items

#include "ItemBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "../../Core/Character/NassauCharacter.h"
#include "InventoryComponent.h"
#include "Engine/Engine.h"

// ================== CONSTRUTOR ==================
AItemBase::AItemBase()
{
    // Não precisa de tick
    PrimaryActorTick.bCanEverTick = false;

    // ===== CRIAR COMPONENTE DE MESH =====
    // Aplicando conceitos de Objetos e Referências do Estado da Arte
    ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
    RootComponent = ItemMesh;

    // Configurar física inicial
    ItemMesh->SetSimulatePhysics(true);
    ItemMesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
    ItemMesh->SetCollisionResponseToAllChannels(ECR_Block);
    ItemMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

    // ===== CRIAR COMPONENTE DE COLISÃO PARA PICKUP =====
    PickupCollision = CreateDefaultSubobject<USphereComponent>(TEXT("PickupCollision"));
    PickupCollision->SetupAttachment(RootComponent);
    PickupCollision->SetSphereRadius(100.0f);
    
    // Configurar colisão para detecção de overlap
    PickupCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PickupCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
    PickupCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    // Valores padrão
    ItemName = TEXT("Item Base");
    ItemDescription = TEXT("Um item básico");
    Weight = 1.0f;
    BaseValue = 10;
    Quantity = 1;
    bIsStackable = true;
    MaxStackSize = 99;
}

// ================== BEGIN PLAY ==================
void AItemBase::BeginPlay()
{
    Super::BeginPlay();

    // Definir cor baseada na raridade
    SetRarityColor();

    // Configurar física
    SetupPhysics();

    // Bind do evento de overlap para pickup automático
    if (PickupCollision)
    {
        PickupCollision->OnComponentBeginOverlap.AddDynamic(this, &AItemBase::OnPickupBeginOverlap);
    }

    // Log de spawn - Aplicando Spawning de Atores do Estado da Arte
    UE_LOG(LogTemp, Warning, TEXT("Item spawned: %s (Raridade: %d)"), 
        *ItemName, (int32)ItemRarity);
}

// ================== FUNÇÕES DE INTERAÇÃO ==================
bool AItemBase::UseItem_Implementation(AActor* User)
{
    if (!User || !bIsUsable)
    {
        return false;
    }

    // Implementação base - classes derivadas devem override
    UE_LOG(LogTemp, Warning, TEXT("%s usado por %s"), 
        *ItemName, *User->GetName());

    // Exemplo: Se for consumível, aplicar efeito
    if (ItemCategory == EItemCategory::Consumable)
    {
        ANassauCharacter* Character = Cast<ANassauCharacter>(User);
        if (Character)
        {
            // Exemplo: Poção de vida cura 25 HP
            if (ItemName.Contains(TEXT("Poção")))
            {
                Character->Heal(25.0f);
                
                if (GEngine)
                {
                    GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, 
                        TEXT("Poção consumida! +25 HP"));
                }
                
                // Reduzir quantidade
                RemoveQuantity(1);
                
                return true;
            }
        }
    }

    return false;
}

bool AItemBase::EquipItem_Implementation(AActor* User)
{
    if (!User || !bIsEquippable)
    {
        return false;
    }

    // Implementação específica em classes derivadas
    UE_LOG(LogTemp, Warning, TEXT("%s equipado por %s"), 
        *ItemName, *User->GetName());

    return true;
}

bool AItemBase::UnequipItem_Implementation(AActor* User)
{
    if (!User || !bIsEquippable)
    {
        return false;
    }

    // Implementação específica em classes derivadas
    UE_LOG(LogTemp, Warning, TEXT("%s desequipado por %s"), 
        *ItemName, *User->GetName());

    return true;
}

void AItemBase::OnPickup_Implementation(AActor* Collector)
{
    if (!Collector)
    {
        return;
    }

    // Tentar adicionar ao inventário
    UInventoryComponent* Inventory = Collector->FindComponentByClass<UInventoryComponent>();
    if (Inventory)
    {
        if (Inventory->AddItem(this, Quantity))
        {
            // Item adicionado com sucesso
            UE_LOG(LogTemp, Warning, TEXT("%s apanhado por %s"), 
                *ItemName, *Collector->GetName());

            // Destruir o ator do mundo
            Destroy();
        }
        else
        {
            // Inventário cheio
            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, 
                    TEXT("Inventário cheio!"));
            }
        }
    }
}

void AItemBase::OnDrop_Implementation(AActor* Dropper)
{
    if (!Dropper)
    {
        return;
    }

    // Spawnar no mundo - Aplicando Spawning de Atores
    FVector DropLocation = Dropper->GetActorLocation() + 
        Dropper->GetActorForwardVector() * 100.0f;
    
    SetActorLocation(DropLocation);
    
    // Ativar física
    if (ItemMesh)
    {
        ItemMesh->SetSimulatePhysics(true);
        
        // Aplicar pequeno impulso - Adicionar um Impulso do Estado da Arte
        FVector ImpulseDirection = Dropper->GetActorForwardVector() + FVector(0, 0, 0.3f);
        ItemMesh->AddImpulse(ImpulseDirection * 300.0f);
    }

    UE_LOG(LogTemp, Warning, TEXT("%s dropado por %s"), 
        *ItemName, *Dropper->GetName());
}

// ================== SETTERS ==================
void AItemBase::SetQuantity(int32 NewQuantity)
{
    Quantity = FMath::Clamp(NewQuantity, 0, MaxStackSize);
    
    // Se quantidade chegar a 0, destruir o item
    if (Quantity <= 0)
    {
        Destroy();
    }
}

void AItemBase::AddQuantity(int32 Amount)
{
    SetQuantity(Quantity + Amount);
}

void AItemBase::RemoveQuantity(int32 Amount)
{
    SetQuantity(Quantity - Amount);
}

// ================== FUNÇÕES AUXILIARES ==================
void AItemBase::SetRarityColor()
{
    // Definir cor baseada na raridade para UI
    switch (ItemRarity)
    {
        case EItemRarity::Common:
            RarityColor = FLinearColor(0.7f, 0.7f, 0.7f); // Cinza
            break;
        case EItemRarity::Uncommon:
            RarityColor = FLinearColor(0.0f, 1.0f, 0.0f); // Verde
            break;
        case EItemRarity::Rare:
            RarityColor = FLinearColor(0.0f, 0.5f, 1.0f); // Azul
            break;
        case EItemRarity::Epic:
            RarityColor = FLinearColor(0.6f, 0.0f, 1.0f); // Roxo
            break;
        case EItemRarity::Legendary:
            RarityColor = FLinearColor(1.0f, 0.5f, 0.0f); // Laranja
            break;
        default:
            RarityColor = FLinearColor::White;
            break;
    }
}

void AItemBase::SetupPhysics()
{
    if (ItemMesh)
    {
        // Configurar propriedades físicas - Simulação da Física
        ItemMesh->SetMassOverrideInKg(NAME_None, Weight);
        ItemMesh->SetLinearDamping(0.5f);
        ItemMesh->SetAngularDamping(0.5f);
        
        // Configurar bounce e friction
        if (ItemMesh->GetBodyInstance())
        {
            ItemMesh->GetBodyInstance()->bLockXRotation = false;
            ItemMesh->GetBodyInstance()->bLockYRotation = false;
            ItemMesh->GetBodyInstance()->bLockZRotation = false;
        }
    }
}

// ================== EVENTOS DE COLISÃO ==================
void AItemBase::OnPickupBeginOverlap(UPrimitiveComponent* OverlappedComponent, 
    AActor* OtherActor, 
    UPrimitiveComponent* OtherComp, 
    int32 OtherBodyIndex, 
    bool bFromSweep, 
    const FHitResult& SweepResult)
{
    // Verificar se é um personagem jogável
    ANassauCharacter* Character = Cast<ANassauCharacter>(OtherActor);
    if (Character)
    {
        // Tentar apanhar automaticamente
        OnPickup(Character);
    }
}