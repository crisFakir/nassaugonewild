# Mapeamento Completo - Estrutura do Relatório ISEP

## ✅ VERIFICAÇÃO: Todos os Pontos do Teu Template

### 📍 Capítulo 3 - Análise e Desenho da Solução

#### 3.1 Domínio do Problema
- ✅ **Contexto de mercado** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.1.1)
- ✅ **Análise dos 3 jogos** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.1.2)
- ✅ **Proposta de valor única** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.1.3)

#### 3.2 Requisitos
- ✅ **8 RF detalhados** → RELATORIO_ESTRUTURA.md (Secção 3.2.1)
- ✅ **4 RNF** → RELATORIO_ESTRUTURA.md (Secção 3.2.2)
- ✅ **Alinhamento com sistemas** → GAME_SYSTEMS.md (todos os sistemas)

#### 3.3 Desenho da Solução
- ✅ **Arquitetura modular** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.2.2)
- ✅ **Tecnologias** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 4.2)
- ✅ **Padrões de design** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.2.3)
- ⚠️ **FALTAM: Diagramas UML** → Vou criar abaixo

### 📍 Capítulo 4 - Implementação da Solução

#### 4.1 Descrição da Implementação
- ✅ **3 Fases** → RELATORIO_ESTRUTURA.md (Secção 4.1.1, 4.1.2, 4.1.3)
- ✅ **Checklist** → RELATORIO_ESTRUTURA_MELHORADA.md (WBS)

#### 4.2 Testes
- ✅ **Todos os tipos** → RELATORIO_ESTRUTURA.md (Secção 4.2)

#### 4.3 Avaliação
- ✅ **Métricas** → RELATORIO_ESTRUTURA.md (Secção 4.3.1)
- ✅ **Comparação** → RELATORIO_ESTRUTURA.md (Secção 4.3.2)

### 📍 Capítulo 5 - Conclusões

#### 5.1 Objetivos Concretizados
- ✅ **Todos** → RELATORIO_ESTRUTURA.md (Secção 5.1)

#### 5.2 Limitações e Trabalho Futuro
- ✅ **Roadmap** → RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.5)

#### 5.3 Apreciação Final
- ✅ **Completo** → RELATORIO_ESTRUTURA.md (Secção 5.3)

---

## 🆕 DIAGRAMAS UML NECESSÁRIOS

### 1. DIAGRAMA DE CASOS DE USO (Use Case)

```plantuml
@startuml
!define RECTANGLE class

skinparam packageStyle rectangle
skinparam shadowing false
skinparam backgroundColor #FEFEFE

actor "Jogador" as player
actor "Sistema" as system

rectangle "Nassau Gone Wild" {
  usecase "Criar Personagem" as UC1
  usecase "Mover Personagem" as UC2
  usecase "Combater" as UC3
  usecase "Navegar" as UC4
  usecase "Interagir com NPCs" as UC5
  usecase "Craftar Items" as UC6
  usecase "Gerir Inventário" as UC7
  usecase "Comandar Pet" as UC8
  usecase "Comprar/Vender" as UC9
  usecase "Construir Base" as UC10
  usecase "Guardar Jogo" as UC11
  usecase "Cozinhar" as UC12
  usecase "Gerir Tripulação" as UC13
  usecase "Explorar Ilhas" as UC14
  usecase "Completar Quests" as UC15
}

player --> UC1
player --> UC2
player --> UC3
player --> UC4
player --> UC5
player --> UC6
player --> UC7
player --> UC8
player --> UC9
player --> UC10
player --> UC11
player --> UC12
player --> UC13
player --> UC14
player --> UC15

UC3 ..> UC2 : <<include>>
UC4 ..> UC13 : <<extend>>
UC6 ..> UC7 : <<include>>
UC12 ..> UC6 : <<extend>>
UC9 ..> UC5 : <<include>>

system --> UC11
system --> UC15
@enduml
```

### 2. DIAGRAMA DE CLASSES

```plantuml
@startuml
skinparam classAttributeIconSize 0
skinparam shadowing false

' Core Classes
class ANassauCharacter {
  - float MaxHealth
  - float CurrentHealth
  - float MaxStamina
  - float CurrentStamina
  - FMetabolismData MetabolismData
  - EMovementState CurrentMovementState
  + void Move(FInputActionValue Value)
  + void Look(FInputActionValue Value)
  + void StartSprint()
  + void StopSprint()
  + void UpdateMetabolism(float DeltaTime)
  + void Interact()
}

class UCharacterMovementComponent {
  - float MaxWalkSpeed
  - float MaxSwimSpeed
  - float JumpZVelocity
  - float GravityScale
  + void TickComponent(float DeltaTime)
  + bool IsSwimming()
  + bool IsFalling()
  + void AddImpulse(FVector Impulse)
}

class APlayerController {
  - UInputComponent* InputComponent
  - APawn* ControlledPawn
  + void SetupInputComponent()
  + void Possess(APawn* InPawn)
  + FRotator GetControlRotation()
}

' Systems
class UMetabolismSystem {
  - float HungerRate
  - float ThirstRate
  - float TemperatureThreshold
  + void UpdateHunger(float DeltaTime)
  + void UpdateThirst(float DeltaTime)
  + void ConsumeFood(FoodItem* Item)
  + float GetHealthRegenRate()
}

class UCombatSystem {
  - float BaseDamage
  - float AttackSpeed
  - ECombatStyle CurrentStyle
  + void PerformAttack()
  + void Block()
  + void Parry()
  + float CalculateDamage(AActor* Target)
}

class UCraftingSystem {
  - TArray<FRecipe> KnownRecipes
  - int32 CraftingLevel
  + bool CanCraft(FRecipe Recipe)
  + void CraftItem(FRecipe Recipe)
  + void LearnRecipe(FRecipe NewRecipe)
}

class UInventoryComponent {
  - TArray<FInventorySlot> Items
  - int32 MaxSlots
  - float MaxWeight
  + bool AddItem(AItem* Item)
  + void RemoveItem(int32 SlotIndex)
  + AItem* GetItem(int32 SlotIndex)
  + float GetCurrentWeight()
}

class APetCompanion {
  - FString PetName
  - EPetType Type
  - int32 Level
  - float Loyalty
  + void FollowOwner()
  + void ExecuteCommand(EPetCommand Command)
  + void Hunt()
  + void Attack(AActor* Target)
}

class AShip {
  - float HullHealth
  - int32 CannonCount
  - float MaxSpeed
  - int32 CrewCapacity
  + void SetSail()
  + void DropAnchor()
  + void FireCannons()
  + void RepairHull(float Amount)
}

' Economy
class UEconomyManager {
  - int32 Gold
  - int32 Silver
  - int32 Bronze
  - TMap<FString, float> Prices
  + bool CanAfford(int32 Price)
  + void AddCurrency(ECurrencyType Type, int32 Amount)
  + void SpendCurrency(int32 Amount)
  + float GetInflationRate()
}

' Relationships
ANassauCharacter "1" *-- "1" UCharacterMovementComponent
ANassauCharacter "1" *-- "1" UMetabolismSystem
ANassauCharacter "1" *-- "1" UCombatSystem
ANassauCharacter "1" *-- "1" UInventoryComponent
ANassauCharacter "0..*" -- "0..*" APetCompanion : owns
ANassauCharacter "0..1" -- "0..1" AShip : captains
APlayerController "1" --> "0..1" ANassauCharacter : controls
UCraftingSystem ..> UInventoryComponent : uses
UEconomyManager ..> UInventoryComponent : modifies

@enduml
```

### 3. DIAGRAMA DE SEQUÊNCIA - Sistema de Combate

```plantuml
@startuml
skinparam sequenceMessageAlign center
skinparam shadowing false

actor Player
participant "Input System" as Input
participant "Player Controller" as PC
participant "Nassau Character" as NC
participant "Combat System" as CS
participant "Animation System" as Anim
participant "Enemy AI" as Enemy
participant "Damage System" as DS

Player -> Input: Press Attack Button
Input -> PC: Attack Input Event
PC -> NC: ProcessAttackInput()

NC -> CS: InitiateAttack()
CS -> CS: CheckStamina()
CS -> CS: ValidateAttackConditions()

alt Has Stamina & Can Attack
    CS -> Anim: PlayAttackAnimation()
    Anim -> Anim: Calculate Animation Time
    
    CS -> CS: CreateHitBox()
    CS -> Enemy: CheckCollision()
    
    alt Hit Detected
        CS -> DS: CalculateDamage()
        DS -> DS: ApplyModifiers()
        DS -> Enemy: ApplyDamage(damage)
        Enemy -> Enemy: UpdateHealth()
        
        alt Enemy Defeated
            Enemy -> NC: GrantExperience()
            Enemy -> NC: DropLoot()
        else Enemy Survives
            Enemy -> CS: InitiateCounterAttack()
        end
    else Miss
        CS -> Anim: PlayMissAnimation()
    end
    
    CS -> NC: ConsumeStamina()
else Cannot Attack
    CS -> NC: ShowErrorMessage("Not enough stamina")
end

@enduml
```

### 4. DIAGRAMA DE SEQUÊNCIA - Sistema de Crafting

```plantuml
@startuml
skinparam shadowing false

actor Player
participant "UI System" as UI
participant "Crafting System" as Craft
participant "Inventory" as Inv
participant "Recipe Database" as RecipeDB
participant "Skill System" as Skill

Player -> UI: Open Crafting Menu
UI -> Craft: RequestAvailableRecipes()
Craft -> RecipeDB: GetKnownRecipes(playerLevel)
RecipeDB --> Craft: RecipeList

Craft -> Inv: GetAvailableItems()
Inv --> Craft: ItemList

Craft -> Craft: FilterCraftableRecipes()
Craft --> UI: DisplayRecipes(craftable)

Player -> UI: Select Recipe
UI -> Craft: RequestCraft(recipeID)

Craft -> RecipeDB: GetRecipeRequirements(recipeID)
RecipeDB --> Craft: Requirements

Craft -> Inv: CheckMaterials(requirements)

alt Has All Materials
    Craft -> Inv: ConsumeMaterials(requirements)
    Craft -> Craft: PerformCrafting()
    
    note over Craft: Mini-game or timer
    
    Craft -> Skill: CalculateSuccess(craftingLevel)
    
    alt Success
        Craft -> Inv: AddItem(craftedItem)
        Craft -> Skill: AddExperience(xp)
        Craft --> UI: ShowSuccess(item)
    else Failure
        Craft --> UI: ShowFailure()
        note right: Materials lost
    end
else Missing Materials
    Craft --> UI: ShowMissingMaterials(list)
end

@enduml
```

### 5. DIAGRAMA DE ESTADOS - Character Movement

```plantuml
@startuml
skinparam shadowing false

[*] --> Idle

Idle --> Walking : Move Input
Idle --> Jumping : Jump Input
Idle --> Crouching : Crouch Input

Walking --> Running : Hold Shift
Walking --> Idle : No Input
Walking --> Jumping : Jump Input
Walking --> Swimming : Enter Water
Walking --> Climbing : Near Climbable

Running --> Sprinting : Double Shift
Running --> Walking : Release Shift
Running --> Sliding : Crouch while Running

Sprinting --> Running : No Stamina
Sprinting --> Walking : Release Shift

Jumping --> Falling : Apex Reached
Falling --> Landing : Ground Contact
Landing --> Idle : Animation Complete

Swimming --> Diving : Submerge
Swimming --> Walking : Exit Water
Diving --> Swimming : Surface
Diving --> Drowning : No Oxygen

Climbing --> Idle : Reach Top
Climbing --> Falling : Release/Fall

Crouching --> Sneaking : Move while Crouched
Sneaking --> Crouching : Stop Moving
Crouching --> Idle : Stand Up

Drowning --> Death : Health = 0
Death --> [*]

@enduml
```

### 6. DIAGRAMA ENTIDADE-RELACIONAMENTO (ER)

```plantuml
@startuml
skinparam shadowing false
skinparam linetype ortho

entity "Player" as player {
  * player_id : UUID
  --
  username : string
  email : string
  created_at : timestamp
  last_login : timestamp
}

entity "Character" as character {
  * character_id : UUID
  --
  player_id : UUID <<FK>>
  name : string
  level : int
  experience : int
  health : float
  stamina : float
  hunger : float
  thirst : float
}

entity "Inventory" as inventory {
  * inventory_id : UUID
  --
  character_id : UUID <<FK>>
  max_slots : int
  max_weight : float
}

entity "Item" as item {
  * item_id : UUID
  --
  name : string
  type : enum
  weight : float
  value : int
  stackable : bool
  max_stack : int
}

entity "InventorySlot" as slot {
  * slot_id : UUID
  --
  inventory_id : UUID <<FK>>
  item_id : UUID <<FK>>
  quantity : int
  position : int
}

entity "Ship" as ship {
  * ship_id : UUID
  --
  owner_id : UUID <<FK>>
  name : string
  type : enum
  hull_health : float
  max_speed : float
  cannon_count : int
}

entity "Crew" as crew {
  * crew_id : UUID
  --
  ship_id : UUID <<FK>>
  character_id : UUID <<FK>>
  role : enum
  loyalty : float
  salary : int
}

entity "Pet" as pet {
  * pet_id : UUID
  --
  owner_id : UUID <<FK>>
  name : string
  species : enum
  level : int
  loyalty : float
  skills : json
}

entity "Quest" as quest {
  * quest_id : UUID
  --
  title : string
  description : text
  type : enum
  reward_gold : int
  reward_xp : int
  required_level : int
}

entity "QuestProgress" as progress {
  * progress_id : UUID
  --
  character_id : UUID <<FK>>
  quest_id : UUID <<FK>>
  status : enum
  started_at : timestamp
  completed_at : timestamp
}

entity "Transaction" as transaction {
  * transaction_id : UUID
  --
  character_id : UUID <<FK>>
  shop_id : UUID <<FK>>
  type : enum
  amount : int
  currency_type : enum
  timestamp : timestamp
}

entity "Shop" as shop {
  * shop_id : UUID
  --
  name : string
  type : enum
  location : point
  owner_npc : UUID
  reputation_required : int
}

entity "Recipe" as recipe {
  * recipe_id : UUID
  --
  name : string
  result_item : UUID <<FK>>
  required_level : int
  ingredients : json
  tools_required : json
}

entity "KnownRecipe" as known {
  * known_id : UUID
  --
  character_id : UUID <<FK>>
  recipe_id : UUID <<FK>>
  learned_at : timestamp
}

' Relationships
player ||--o{ character : "has"
character ||--|| inventory : "owns"
inventory ||--o{ slot : "contains"
slot }o--|| item : "holds"
character ||--o{ ship : "owns"
ship ||--o{ crew : "has"
character ||--o{ pet : "owns"
character ||--o{ progress : "tracks"
progress }o--|| quest : "for"
character ||--o{ transaction : "makes"
transaction }o--|| shop : "at"
character ||--o{ known : "knows"
known }o--|| recipe : "recipe"
recipe }o--|| item : "produces"

@enduml
```

### 7. DIAGRAMA DE COMPONENTES

```plantuml
@startuml
skinparam component {
  BackgroundColor<<Core>> LightBlue
  BackgroundColor<<Gameplay>> LightGreen
  BackgroundColor<<UI>> LightYellow
  BackgroundColor<<Data>> LightGray
  BackgroundColor<<Network>> LightPink
}
skinparam shadowing false

package "Nassau Gone Wild System" {
  
  package "Presentation Layer" {
    component [Main Menu] <<UI>>
    component [HUD] <<UI>>
    component [Inventory UI] <<UI>>
    component [Crafting UI] <<UI>>
    component [Dialogue UI] <<UI>>
    component [Settings] <<UI>>
  }
  
  package "Game Logic Layer" {
    component [Character Controller] <<Core>>
    component [Combat System] <<Gameplay>>
    component [Movement System] <<Core>>
    component [Crafting System] <<Gameplay>>
    component [Economy Manager] <<Gameplay>>
    component [Quest System] <<Gameplay>>
    component [Pet System] <<Gameplay>>
    component [Naval System] <<Gameplay>>
  }
  
  package "Core Services" {
    component [Input Manager] <<Core>>
    component [Save/Load System] <<Core>>
    component [Audio Manager] <<Core>>
    component [Physics Engine] <<Core>>
    component [AI Framework] <<Core>>
  }
  
  package "Data Layer" {
    component [Game Database] <<Data>>
    component [Asset Manager] <<Data>>
    component [Configuration] <<Data>>
    database "Save Files" as saves
  }
  
  package "Network Layer" {
    component [Multiplayer Manager] <<Network>>
    component [Steam Integration] <<Network>>
    cloud "Cloud Saves" as cloud
  }
}

' UI Connections
[HUD] --> [Character Controller]
[Inventory UI] --> [Character Controller]
[Crafting UI] --> [Crafting System]
[Dialogue UI] --> [Quest System]

' Game Logic Connections
[Character Controller] --> [Movement System]
[Character Controller] --> [Combat System]
[Character Controller] --> [Input Manager]
[Combat System] --> [Physics Engine]
[Pet System] --> [AI Framework]
[Naval System] --> [Physics Engine]

' Data Connections
[Save/Load System] --> saves
[Save/Load System] --> [Game Database]
[Asset Manager] --> [Configuration]
[Multiplayer Manager] --> cloud

' Cross-layer
[Economy Manager] --> [Game Database]
[Quest System] --> [Game Database]
[Crafting System] --> [Asset Manager]

@enduml
```

### 8. DIAGRAMA DE OBJETOS (Exemplo Runtime)

```plantuml
@startuml
skinparam shadowing false

object "player1:ANassauCharacter" as player1 {
  Name = "Jack Sparrow"
  Level = 15
  Health = 85/100
  Stamina = 60/100
  Hunger = 70/100
  Thirst = 45/100
  Gold = 1250
}

object "pet1:APetCompanion" as pet1 {
  Name = "Polly"
  Type = Parrot
  Level = 8
  Loyalty = 95%
  Command = Following
}

object "ship1:AShip" as ship1 {
  Name = "Black Pearl"
  Type = Frigate
  HullHealth = 450/500
  Cannons = 24
  Speed = 35 knots
}

object "inventory1:UInventoryComponent" as inv1 {
  MaxSlots = 30
  UsedSlots = 12
  Weight = 45.3/100
}

object "sword1:AWeapon" as sword1 {
  Name = "Cutlass"
  Damage = 45
  Durability = 80/100
  Enchantment = Fire
}

object "food1:AConsumable" as food1 {
  Name = "Rum"
  Quantity = 5
  Effect = +Stamina, -Accuracy
}

object "quest1:ActiveQuest" as quest1 {
  Title = "Find the Kraken"
  Status = InProgress
  Objective = "Sail to Mysterious Waters"
  Progress = 2/5
  Reward = 500 Gold
}

object "crew1:ACrewMember" as crew1 {
  Name = "Gibbs"
  Role = FirstMate
  Loyalty = 85%
  Skill = Navigation
}

player1 --> pet1 : owns
player1 --> ship1 : captains
player1 --> inv1 : has
inv1 --> sword1 : contains
inv1 --> food1 : contains
player1 --> quest1 : pursuing
ship1 --> crew1 : employs

@enduml
```

---

## 📊 RESUMO DE COBERTURA

### ✅ Documentos Existentes que Cobrem os Requisitos:

1. **RELATORIO_ESTRUTURA.md** - Estrutura base
2. **RELATORIO_ESTRUTURA_MELHORADA.md** - Análise de mercado e arquitetura
3. **GAME_SYSTEMS.md** - Detalhes de todos os sistemas
4. **DEVELOPMENT.md** - Arquitetura técnica
5. **TUTORIAL_CHARACTER_CONTROLLER.md** - Implementação detalhada

### ✅ Diagramas UML Criados Agora:

1. **Use Case Diagram** - 15 casos de uso principais
2. **Class Diagram** - 10+ classes core com relações
3. **Sequence Diagram (Combat)** - Fluxo de combate
4. **Sequence Diagram (Crafting)** - Fluxo de crafting
5. **State Diagram** - Estados de movimento
6. **ER Diagram** - 14 entidades com relações
7. **Component Diagram** - Arquitetura de componentes
8. **Object Diagram** - Exemplo runtime

---

## 🎯 COMO USAR NO TEU RELATÓRIO:

### Para o Capítulo 3:
```
3.1 - Usa RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.1)
3.2 - Usa RELATORIO_ESTRUTURA.md (Secção 3.2) + GAME_SYSTEMS.md
3.3 - Usa RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.2) + Diagramas UML acima
```

### Para o Capítulo 4:
```
4.1 - Usa RELATORIO_ESTRUTURA.md (Secção 4.1) + WBS do MELHORADA
4.2 - Usa RELATORIO_ESTRUTURA.md (Secção 4.2)
4.3 - Usa RELATORIO_ESTRUTURA.md (Secção 4.3)
```

### Para o Capítulo 5:
```
5.1 - Usa RELATORIO_ESTRUTURA.md (Secção 5.1)
5.2 - Usa RELATORIO_ESTRUTURA_MELHORADA.md (Secção 3.5)
5.3 - Usa RELATORIO_ESTRUTURA.md (Secção 5.3)
```

### Ferramentas para Gerar os Diagramas:
- **PlantUML**: Online em https://www.plantuml.com/plantuml/uml/
- **Draw.io**: Para editar e melhorar
- **Visual Paradigm**: Para versões mais profissionais

Todos os diagramas estão em formato PlantUML, podes copiar o código e gerar as imagens!