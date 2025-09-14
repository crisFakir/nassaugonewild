# Capítulo 3 - Análise e Desenho da Solução

## Introdução

Este capítulo apresenta uma análise detalhada do problema e o desenho da solução proposta para o desenvolvimento do Nassau Gone Wild. Partindo de uma compreensão geral do domínio do problema, progride-se para especificações técnicas detalhadas, incluindo requisitos funcionais e não funcionais, arquitetura do sistema e modelos de dados. A solução foi desenhada seguindo as melhores práticas de engenharia de software, com foco na modularidade, escalabilidade e manutenibilidade.

## Análise Comparativa - Justificação da Escolha Tecnológica

Antes de detalhar a solução, apresenta-se uma análise quantitativa que fundamenta a escolha do Unreal Engine como motor de desenvolvimento:

### Tabela de Avaliação Ponderada

| Fatores de Comparação | Peso (%) | UNREAL ENGINE | UNITY | Score UE | Score Unity |
|----------------------|----------|---------------|--------|----------|-------------|
| **Qualidade Gráfica** | 25% | 95/100 | 70/100 | 23.75 | 17.50 |
| **Ferramentas Integradas** | 20% | 90/100 | 65/100 | 18.00 | 13.00 |
| **Curva de Aprendizagem** | 15% | 70/100 | 85/100 | 10.50 | 12.75 |
| **Adequação ao Projeto** | 15% | 95/100 | 60/100 | 14.25 | 9.00 |
| **Custo-Benefício** | 10% | 85/100 | 75/100 | 8.50 | 7.50 |
| **Marketplace/Assets** | 10% | 90/100 | 70/100 | 9.00 | 7.00 |
| **Competências Futuras** | 5% | 90/100 | 75/100 | 4.50 | 3.75 |
| **TOTAL** | **100%** | - | - | **88.50** | **70.50** |

### Justificação dos Scores

**Qualidade Gráfica (25%)**: O Unreal Engine destaca-se com tecnologias como Lumen, Nanite e Ray Tracing, essenciais para criar o ambiente imersivo de pirataria pretendido.

**Ferramentas Integradas (20%)**: UE oferece multiplayer, AI behavior trees, save system e MetaHumans nativamente, enquanto Unity requer plugins externos.

**Curva de Aprendizagem (15%)**: Unity tem vantagem com C#, mas Blueprints do UE compensam parcialmente a complexidade do C++.

**Adequação ao Projeto (15%)**: Para um RPG 3D de mundo aberto com foco em gráficos e física realista, UE é claramente superior.

**Custo-Benefício (10%)**: Ambos são gratuitos inicialmente, mas o modelo de royalties do UE (5% após $3000/trimestre) é mais favorável para projetos indie.

**Marketplace/Assets (10%)**: FAB Marketplace do UE oferece assets de alta qualidade incluindo MetaHumans, crucial para o desenvolvimento rápido.

**Competências Futuras (5%)**: C++ é a linguagem standard da indústria AAA, oferecendo melhores perspetivas profissionais.

## 3.1 Domínio do Problema

[Já escrito - a ser inserido]

## 3.2 Requisitos Funcionais e Não Funcionais

### 3.2.1 Requisitos Funcionais

| ID | Requisito | Descrição | Prioridade |
|----|-----------|-----------|------------|
| **RF01** | **Menu Inicial** | O sistema deve apresentar um menu principal com opções de Novo Jogo, Carregar Jogo e Sair. Interface intuitiva com feedback visual. | Alta |
| **RF02** | **Sistema de Personagem** | Movimentos fluidos do personagem, criação e customização básica. Sistema de metabolismo incluindo fome, sede, saúde (0-100HP) e stamina com regeneração. | Alta |
| **RF03** | **Sistema de Combate** | Combate corpo a corpo (punhos, pontapés, espadas e facas). Combate à distância com armas de fogo históricas. Combate naval com mecânicas básicas. | Alta |
| **RF04** | **Mundo Aberto** | Mundo explorável com áreas diversificadas, incluindo ilhas e ambientes marítimos. Transições fluidas entre áreas. | Alta |
| **RF05** | **Sistema de Inventário** | Coleção e gestão de items. Inventário com capacidade de armazenar vários tipos de items com categorização básica. | Alta |
| **RF06** | **Sistema de Crafting** | Criação de items básicos, melhorias de equipamentos e sistema de construção simplificado. | Média |
| **RF07** | **Sistema de Navegação** | Navegação marítima com física da água realista. Exploração terrestre a pé com movimentos naturais. | Alta |
| **RF08** | **Sistema de Pets** | Captura e treino de companheiros. Comandos básicos: atacar, defender e caçar. | Baixa |
| **RF09** | **Sistema de Save/Load** | Garantia de persistência dos dados do jogo, permitindo guardar e carregar progresso de forma confiável. | Alta |

### 3.2.2 Requisitos Não Funcionais

| ID | Requisito | Descrição | Justificação |
|----|-----------|-----------|--------------|
| **RNF01** | **Motor de Desenvolvimento** | Utilização do Unreal Engine 5.4+ como plataforma base de desenvolvimento | Capacidades gráficas superiores, ferramentas integradas |
| **RNF02** | **Fonte de Assets** | Uso do FAB Marketplace para aquisição de modelos, texturas e animações | Redução do tempo de desenvolvimento, qualidade profissional |
| **RNF03** | **Linguagem Principal** | Desenvolvimento de sistemas core em C++ | Performance crítica, controlo de memória |
| **RNF04** | **Prototipagem Visual** | Utilização de Blueprints para UI e lógica de gameplay | Iteração rápida, facilidade de ajustes |
| **RNF05** | **Controlo de Versões** | Git com Git LFS para versionamento de código e assets | Gestão eficiente de ficheiros grandes, histórico de alterações |

## 3.3 Desenho da Solução

### 3.3.1 Arquitetura Global do Sistema

A solução adota uma arquitetura modular em camadas, seguindo o padrão Model-View-Controller (MVC) adaptado para desenvolvimento de jogos.

#### Justificação da Arquitetura com Base nos Requisitos

A arquitetura em 4 camadas foi escolhida para responder diretamente aos requisitos identificados:

| Camada | Requisitos Atendidos | Justificação |
|--------|---------------------|--------------|
| **Presentation Layer** | RF01 (Menu), RF05 (UI Inventário), RF06 (UI Crafting) | Separação clara entre lógica e apresentação permite iteração rápida com Blueprints (RNF04) |
| **Game Logic Layer** | RF02-RF08 (todos os sistemas de gameplay) | Modularização permite desenvolvimento paralelo e testes independentes de cada sistema |
| **Core Services** | RF09 (Save/Load), RF05 (Inventário), RNF03 (C++ Performance) | Serviços centralizados em C++ garantem performance e persistência confiável |
| **Data Layer** | RNF05 (Git/LFS), RF09 (Persistência) | Abstração de dados facilita versionamento e garantia de integridade |

Esta arquitetura garante:
- **RF04 (Mundo Aberto)**: Streaming eficiente através da separação de camadas
- **RF09 (Save/Load)**: Sistema robusto de persistência em camada dedicada
- **RNF01 (Unreal Engine)**: Aproveitamento total das capacidades do motor

```
┌─────────────────────────────────────────────────────────┐
│                   Presentation Layer                     │
│     ┌─────────────┐          ┌─────────────┐           │
│     │ Main Menu   │          │   Game UI   │           │
│     └─────────────┘          └─────────────┘           │
└─────────────────────────────────────────────────────────┘
                            ↕
┌─────────────────────────────────────────────────────────┐
│                    Game Logic Layer                      │
│  ┌──────────────┐ ┌──────────────┐ ┌──────────────┐   │
│  │  Character   │ │    Combat    │ │   Crafting   │   │
│  │    System    │ │    System    │ │    System    │   │
│  └──────────────┘ └──────────────┘ └──────────────┘   │
│                  ┌──────────────┐                       │
│                  │  Pet System  │                       │
│                  └──────────────┘                       │
└─────────────────────────────────────────────────────────┘
                            ↕
┌─────────────────────────────────────────────────────────┐
│                     Core Services                        │
│  ┌──────────────┐ ┌──────────────┐ ┌──────────────┐   │
│  │  Save/Load   │ │   Physics    │ │  Inventory   │   │
│  │    System    │ │    Engine    │ │   Manager    │   │
│  └──────────────┘ └──────────────┘ └──────────────┘   │
└─────────────────────────────────────────────────────────┘
                            ↕
┌─────────────────────────────────────────────────────────┐
│                      Data Layer                          │
│                  ┌──────────────┐                       │
│                  │  Game Data   │                       │
│                  └──────────────┘                       │
└─────────────────────────────────────────────────────────┘
```

### 3.3.2 Diagrama de Domínio do Negócio

```mermaid
classDiagram
    class Player {
        +String name
        +int level
        +float experience
        +login()
        +createCharacter()
        +saveProgress()
    }
    
    class Character {
        +String characterName
        +Attributes attributes
        +Metabolism metabolism
        +Equipment equipment
        +move()
        +attack()
        +interact()
    }
    
    class Metabolism {
        +float hunger
        +float thirst
        +float health
        +float stamina
        +update()
        +consume()
        +regenerate()
    }
    
    class Inventory {
        +List~Item~ items
        +int maxSlots
        +float maxWeight
        +addItem()
        +removeItem()
        +sortItems()
    }
    
    class Item {
        +String name
        +ItemType type
        +float weight
        +int value
        +use()
        +drop()
    }
    
    class Weapon {
        +float damage
        +float durability
        +WeaponType type
        +attack()
        +repair()
    }
    
    class Ship {
        +String shipName
        +float hullHealth
        +int cannonCount
        +float speed
        +sail()
        +anchor()
        +fire()
    }
    
    class Crew {
        +List~NPC~ members
        +float morale
        +float loyalty
        +hire()
        +dismiss()
        +command()
    }
    
    class Pet {
        +String petName
        +PetType type
        +int level
        +List~Ability~ abilities
        +follow()
        +attack()
        +fetch()
    }
    
    class Shop {
        +ShopType type
        +List~Item~ stock
        +float priceModifier
        +buy()
        +sell()
        +restock()
    }
    
    class Quest {
        +String title
        +String description
        +QuestType type
        +Reward reward
        +accept()
        +complete()
        +abandon()
    }
    
    class NPC {
        +String name
        +NPCType type
        +int relationshipLevel
        +interact()
        +trade()
        +giveMission()
    }
    
    class World {
        +List~Island~ islands
        +Weather weather
        +TimeOfDay time
        +generate()
        +update()
    }
    
    class Island {
        +String name
        +List~Location~ locations
        +List~Resource~ resources
        +explore()
        +discover()
    }

    Player "1" --> "1..*" Character : creates
    Character "1" --> "1" Metabolism : has
    Character "1" --> "1" Inventory : owns
    Character "0..1" --> "0..1" Ship : captains
    Character "0..*" --> "0..*" Pet : tames
    Ship "1" --> "1" Crew : employs
    Inventory "1" --> "0..*" Item : contains
    Item <|-- Weapon : inherits
    Character "1" --> "0..*" Quest : undertakes
    World "1" --> "1..*" Island : contains
    Island "1" --> "0..*" Shop : hosts
    Island "1" --> "0..*" NPC : populates
    Shop "1" --> "0..*" Item : sells
    NPC "1" --> "0..*" Quest : offers
    Character "1" --> "0..*" NPC : interacts
```

### 3.3.3 Padrões de Design Aplicados

| Padrão | Aplicação | Justificação |
|--------|-----------|--------------|
| **Singleton** | GameManager, SaveSystem | Garantir instância única de sistemas críticos |
| **Observer** | Sistema de Eventos, UI Updates | Desacoplamento entre sistemas |
| **State Machine** | Character States, AI Behavior | Gestão clara de estados complexos |
| **Factory** | Item Creation, NPC Spawning | Criação padronizada de objetos |
| **Object Pool** | Projectiles, Effects | Otimização de performance |
| **Strategy** | Combat Styles, AI Tactics | Comportamentos intercambiáveis |
| **Command** | Input System, Action Queue | Undo/Redo, replay de ações |
| **Component** | Character Abilities, Ship Parts | Composição flexível de funcionalidades |

### 3.3.4 Especificação Global do Sistema

Com base nos diagramas apresentados, o sistema Nassau Gone Wild opera segundo a seguinte especificação:

#### Fluxo Principal de Execução

1. **Inicialização** (Diagrama de Componentes - Data Layer)
   - Carregamento de configurações e assets
   - Inicialização dos Core Services
   - Setup do Game Database

2. **Menu Principal** (UC Diagrama - UC1, RF01)
   - Opções de novo jogo ou carregar
   - Configurações de sistema
   - Transição para gameplay

3. **Gameplay Loop** (Diagrama de Classes + Sequência)
   - **Input Processing**: Captura e processamento de comandos
   - **Game Logic Update**: Atualização de todos os sistemas
   - **Physics Simulation**: Cálculos de física (Chaos Engine)
   - **AI Processing**: Comportamento de NPCs e Pets
   - **Rendering**: Apresentação visual (Lumen/Nanite)

4. **Sistemas Concorrentes** (Diagrama de Domínio)
   - Metabolismo atualiza a cada frame (RF02)
   - Save/Load persiste estados periodicamente (RF09)
   - Sistema de navegação processa física continuamente (RF07)

### 3.3.5 Modelo de Dados

O modelo de dados segue uma abordagem híbrida, combinando:
- **Dados Estruturados**: Para inventário, stats, progressão (SQLite local)
- **Dados Binários**: Para saves rápidos, configurações (serialização UE)
- **Dados em Memória**: Para runtime, combate, física (estruturas C++)

#### Justificação do Modelo de Dados com Base nos Artefactos

A escolha do modelo híbrido justifica-se pela análise dos requisitos e diagramas:

| Tipo de Dados | Artefactos Relacionados | Justificação |
|---------------|------------------------|--------------|
| **SQLite (Estruturado)** | Diagrama de Domínio (Player, Character, Inventory) | RF05 exige queries complexas para inventário; RF09 requer persistência confiável |
| **Serialização Binária** | Diagrama de Classes (ANassauCharacter, UMetabolismSystem) | RF02 necessita saves rápidos de estados complexos; RNF01 (UE) suporta serialização nativa |
| **Estruturas em Memória** | Diagrama de Sequência (Combat Flow) | RF03 requer acesso instantâneo para combate; RNF03 (C++) permite gestão eficiente |

##### Mapeamento Entidade-Dados

Com base no Diagrama de Domínio:

```
Player (SQLite - Tabela persistente)
  └── Character (Híbrido)
      ├── Attributes (Memória - Performance)
      ├── Metabolism (Memória + Binário - Estado volátil)
      ├── Inventory (SQLite - Queries complexas)
      └── Equipment (Binário - Save rápido)

Ship (Binário - Estado complexo)
  └── Crew (SQLite - Relações N:M)

World (Procedural + Cache)
  └── Islands (Streaming - Chunks binários)
      └── Locations (SQLite - POIs persistentes)
```

Esta arquitetura de dados garante:
- **Performance** (RNF03): Dados críticos em memória com C++
- **Persistência** (RF09): Sistema save/load robusto e confiável
- **Versionamento** (RNF05): Git LFS para dados binários grandes
- **Integridade** (RF05): Gestão consistente do inventário

### 3.3.6 Diagramas e Descrições de Casos de Uso

#### 3.3.6.1 UC Menu e Sistema de Personagem (RF01, RF02)

##### Descrições dos Casos de Uso

| ID | Caso de Uso | Descrição | Pré-condições | Pós-condições |
|----|-------------|-----------|---------------|---------------|
| UC1_1 | Iniciar Jogo | O jogador acede ao menu principal do jogo | Jogo instalado e executado | Menu principal apresentado |
| UC1_2 | Novo Jogo | Criar uma nova partida desde o início | Menu principal ativo | Personagem criado e mundo iniciado |
| UC1_3 | Carregar Jogo | Retomar uma partida previamente guardada | Existir pelo menos um save | Jogo carregado no estado guardado |
| UC1_4 | Sair do Jogo | Encerrar a aplicação | Menu principal ativo | Aplicação fechada |
| UC2_1 | Criar Personagem | Processo de criação de novo personagem | Novo jogo iniciado | Personagem criado com atributos base |
| UC2_2 | Personalizar Aparência | Ajustar características visuais do personagem | Em criação de personagem | Aparência definida |
| UC2_3 | Definir Nome | Atribuir nome único ao personagem | Em criação de personagem | Nome validado e atribuído |
| UC2_4 | Movimentar Personagem | Controlar movimento básico do personagem | Personagem no mundo | Posição atualizada |
| UC2_5 | Correr/Sprint | Movimento acelerado consumindo stamina | Personagem em movimento, stamina > 0 | Velocidade aumentada, stamina reduzida |
| UC2_6 | Saltar | Executar salto vertical ou direcional | Personagem no chão | Impulso vertical aplicado |
| UC2_7 | Nadar | Movimento aquático quando em água | Personagem na água | Física de natação ativa |

```plantuml
@startuml
skinparam packageStyle rectangle
skinparam shadowing false

actor "Jogador" as player
actor "Sistema" as system

rectangle "Menu e Personagem" {
  usecase "Iniciar Jogo" as UC1_1
  usecase "Novo Jogo" as UC1_2
  usecase "Carregar Jogo" as UC1_3
  usecase "Sair do Jogo" as UC1_4
  usecase "Criar Personagem" as UC2_1
  usecase "Personalizar Aparência" as UC2_2
  usecase "Definir Nome" as UC2_3
  usecase "Movimentar Personagem" as UC2_4
  usecase "Correr/Sprint" as UC2_5
  usecase "Saltar" as UC2_6
  usecase "Nadar" as UC2_7
}

player --> UC1_1
UC1_1 ..> UC1_2 : <<extend>>
UC1_1 ..> UC1_3 : <<extend>>
UC1_1 ..> UC1_4 : <<extend>>

UC1_2 --> UC2_1
UC2_1 ..> UC2_2 : <<include>>
UC2_1 ..> UC2_3 : <<include>>

UC1_3 --> system : valida save

player --> UC2_4
UC2_4 ..> UC2_5 : <<extend>>
UC2_4 ..> UC2_6 : <<extend>>
UC2_4 ..> UC2_7 : <<extend>>

@enduml
```

#### 3.3.6.2 UC Sistema de Combate (RF03)

##### Descrições dos Casos de Uso

| ID | Caso de Uso | Descrição | Pré-condições | Pós-condições |
|----|-------------|-----------|---------------|---------------|
| UC3_1 | Iniciar Combate | Entrar em modo de combate com inimigo | Inimigo ao alcance ou provocado | Modo combate ativo |
| UC3_2 | Atacar Corpo a Corpo | Executar ataque melee contra alvo | Em combate, alcance próximo | Dano aplicado se acertar |
| UC3_3 | Usar Punhos | Combate desarmado com punhos e pontapés | Sem arma equipada | Dano baixo aplicado |
| UC3_4 | Usar Espada | Ataque com arma branca cortante | Espada equipada | Dano médio-alto, durabilidade reduzida |
| UC3_5 | Usar Faca | Ataque rápido com arma perfurante | Faca equipada | Dano médio, ataque rápido |
| UC3_6 | Atacar à Distância | Disparar projétil contra alvo | Arma de fogo equipada | Munição consumida, dano aplicado |
| UC3_7 | Usar Pistola | Disparo único de curto-médio alcance | Pistola equipada e carregada | Tiro disparado, recarga necessária |
| UC3_8 | Usar Mosquete | Disparo potente de longo alcance | Mosquete equipado | Alto dano, recarga lenta |
| UC3_9 | Bloquear | Reduzir dano recebido com defesa | Em combate, stamina > 0 | Dano reduzido, stamina consumida |
| UC3_10 | Esquivar | Evitar ataque com movimento evasivo | Em combate, stamina > 10 | Invulnerabilidade momentânea |
| UC3_11 | Combate Naval | Batalha entre embarcações | No navio, em águas navegáveis | Navio inimigo danificado/afundado |
| UC3_12 | Disparar Canhões | Atacar com artilharia naval | Canhões carregados, alvo em mira | Projéteis disparados, recarga iniciada |
| UC3_13 | Abordar Navio | Invadir navio inimigo para combate | Navios próximos, velocidade baixa | Transição para combate corpo a corpo |

```plantuml
@startuml
skinparam packageStyle rectangle
skinparam shadowing false

actor "Jogador" as player
actor "Inimigo" as enemy

rectangle "Sistema de Combate" {
  usecase "Iniciar Combate" as UC3_1
  usecase "Atacar Corpo a Corpo" as UC3_2
  usecase "Usar Punhos" as UC3_3
  usecase "Usar Espada" as UC3_4
  usecase "Usar Faca" as UC3_5
  usecase "Atacar à Distância" as UC3_6
  usecase "Usar Pistola" as UC3_7
  usecase "Usar Mosquete" as UC3_8
  usecase "Bloquear" as UC3_9
  usecase "Esquivar" as UC3_10
  usecase "Combate Naval" as UC3_11
  usecase "Disparar Canhões" as UC3_12
  usecase "Abordar Navio" as UC3_13
}

player --> UC3_1
UC3_1 --> UC3_2
UC3_1 --> UC3_6

UC3_2 ..> UC3_3 : <<extend>>
UC3_2 ..> UC3_4 : <<extend>>
UC3_2 ..> UC3_5 : <<extend>>

UC3_6 ..> UC3_7 : <<extend>>
UC3_6 ..> UC3_8 : <<extend>>

player --> UC3_9
player --> UC3_10

player --> UC3_11
UC3_11 ..> UC3_12 : <<include>>
UC3_11 ..> UC3_13 : <<extend>>

enemy --> UC3_1

@enduml
```

#### 3.3.6.3 UC Inventário e Crafting (RF05, RF06)

##### Descrições dos Casos de Uso

| ID | Caso de Uso | Descrição | Pré-condições | Pós-condições |
|----|-------------|-----------|---------------|---------------|
| UC5_1 | Abrir Inventário | Aceder ao menu de gestão de items | Personagem ativo | Interface inventário visível |
| UC5_2 | Recolher Item | Apanhar item do mundo para inventário | Item ao alcance, espaço disponível | Item adicionado ao inventário |
| UC5_3 | Equipar Item | Colocar item em slot de equipamento | Item equipável no inventário | Item equipado e stats atualizados |
| UC5_4 | Largar Item | Remover item do inventário para o mundo | Item selecionado | Item removido, spawned no mundo |
| UC5_5 | Organizar Items | Reorganizar items nos slots | Inventário aberto | Items reorganizados |
| UC5_6 | Verificar Peso | Consultar peso atual vs capacidade | Inventário aberto | Informação de peso apresentada |
| UC6_1 | Abrir Menu Craft | Aceder interface de criação de items | Personagem ativo | Menu crafting visível |
| UC6_2 | Selecionar Receita | Escolher item para craftar | Menu craft aberto, receitas conhecidas | Receita selecionada |
| UC6_3 | Verificar Materiais | Confirmar recursos necessários | Receita selecionada | Disponibilidade mostrada |
| UC6_4 | Craftar Item | Criar novo item com recursos | Materiais suficientes | Item criado, recursos consumidos |
| UC6_5 | Melhorar Equipamento | Aprimorar stats de equipamento | Item melhorável, recursos disponíveis | Item melhorado |
| UC6_6 | Construir Estrutura | Criar elementos de construção | Modo construção, recursos disponíveis | Estrutura colocada no mundo |

```plantuml
@startuml
skinparam packageStyle rectangle
skinparam shadowing false

actor "Jogador" as player
actor "Sistema" as system

rectangle "Inventário e Crafting" {
  usecase "Abrir Inventário" as UC5_1
  usecase "Recolher Item" as UC5_2
  usecase "Equipar Item" as UC5_3
  usecase "Largar Item" as UC5_4
  usecase "Organizar Items" as UC5_5
  usecase "Verificar Peso" as UC5_6
  
  usecase "Abrir Menu Craft" as UC6_1
  usecase "Selecionar Receita" as UC6_2
  usecase "Verificar Materiais" as UC6_3
  usecase "Craftar Item" as UC6_4
  usecase "Melhorar Equipamento" as UC6_5
  usecase "Construir Estrutura" as UC6_6
}

player --> UC5_1
player --> UC5_2
UC5_2 --> system : verifica espaço

UC5_1 ..> UC5_3 : <<extend>>
UC5_1 ..> UC5_4 : <<extend>>
UC5_1 ..> UC5_5 : <<extend>>
UC5_1 --> UC5_6

player --> UC6_1
UC6_1 --> UC6_2
UC6_2 --> UC6_3
UC6_3 --> system : valida recursos
UC6_2 ..> UC6_4 : <<extend>>
UC6_2 ..> UC6_5 : <<extend>>
UC6_2 ..> UC6_6 : <<extend>>

UC6_4 ..> UC5_1 : <<include>>

@enduml
```

#### 3.3.6.4 UC Navegação e Exploração (RF04, RF07)

##### Descrições dos Casos de Uso

| ID | Caso de Uso | Descrição | Pré-condições | Pós-condições |
|----|-------------|-----------|---------------|---------------|
| UC4_1 | Explorar Mundo | Navegar livremente pelo mundo aberto | Personagem no mundo | Novas áreas descobertas |
| UC4_2 | Explorar Ilha | Investigar ilha específica a pé | Personagem em terra | Pontos de interesse revelados |
| UC4_3 | Descobrir Locais | Encontrar novos pontos de interesse | Exploração ativa | Local adicionado ao mapa |
| UC4_4 | Abrir Mapa | Consultar mapa do mundo | Personagem ativo | Interface mapa visível |
| UC4_5 | Marcar Localização | Adicionar marcador personalizado | Mapa aberto | Marcador criado no mapa |
| UC7_1 | Navegar Navio | Controlar embarcação no mar | A bordo do navio, capitão | Navio em movimento |
| UC7_2 | Içar Velas | Ajustar velas para velocidade | No navio, próximo das velas | Velocidade alterada |
| UC7_3 | Virar Leme | Controlar direção do navio | No leme | Direção alterada |
| UC7_4 | Largar Âncora | Parar navio na posição atual | No navio, águas calmas | Navio ancorado |
| UC7_5 | Subir ao Mastro | Escalar mastro para observação | No navio, parado ou lento | Vista elevada ativa |
| UC7_6 | Explorar Submarino | Mergulhar para exploração subaquática | Em águas profundas | Ambiente submarino acessível |

```plantuml
@startuml
skinparam packageStyle rectangle
skinparam shadowing false

actor "Jogador" as player
actor "Sistema" as system

rectangle "Navegação e Exploração" {
  usecase "Explorar Mundo" as UC4_1
  usecase "Explorar Ilha" as UC4_2
  usecase "Descobrir Locais" as UC4_3
  usecase "Abrir Mapa" as UC4_4
  usecase "Marcar Localização" as UC4_5
  
  usecase "Navegar Navio" as UC7_1
  usecase "Içar Velas" as UC7_2
  usecase "Virar Leme" as UC7_3
  usecase "Largar Âncora" as UC7_4
  usecase "Subir ao Mastro" as UC7_5
  usecase "Explorar Submarino" as UC7_6
}

player --> UC4_1
UC4_1 ..> UC4_2 : <<extend>>
UC4_1 ..> UC4_3 : <<extend>>

player --> UC4_4
UC4_4 ..> UC4_5 : <<extend>>

player --> UC7_1
UC7_1 ..> UC7_2 : <<include>>
UC7_1 ..> UC7_3 : <<include>>
UC7_1 ..> UC7_4 : <<extend>>
UC7_1 ..> UC7_5 : <<extend>>
UC7_1 ..> UC7_6 : <<extend>>

system --> UC4_3 : gera eventos

@enduml
```

#### 3.3.6.5 UC Sistema de Pets (RF08)

##### Descrições dos Casos de Uso

| ID | Caso de Uso | Descrição | Pré-condições | Pós-condições |
|----|-------------|-----------|---------------|---------------|
| UC8_1 | Capturar Pet | Processo de captura de animal selvagem | Animal enfraquecido, item captura disponível | Pet capturado com sucesso |
| UC8_2 | Domesticar Pet | Tornar animal capturado em companheiro | Pet capturado, tempo/recursos investidos | Pet domesticado e leal |
| UC8_3 | Nomear Pet | Atribuir nome personalizado ao pet | Pet domesticado | Nome definido |
| UC8_4 | Comandar Pet | Dar ordens ao companheiro | Pet ativo e próximo | Comando iniciado |
| UC8_5 | Ordenar Atacar | Pet ataca alvo designado | Em combate, alvo válido | Pet engaja em combate |
| UC8_6 | Ordenar Defender | Pet protege jogador ou área | Pet ativo | Pet em modo defensivo |
| UC8_7 | Ordenar Caçar | Pet procura recursos ou presas | Pet com habilidade caça | Pet inicia busca autónoma |
| UC8_8 | Ordenar Seguir | Pet acompanha jogador | Pet ativo | Pet segue jogador |
| UC8_9 | Treinar Pet | Melhorar habilidades do pet | Pet com experiência suficiente | Nível ou habilidade aumentada |
| UC8_10 | Alimentar Pet | Fornecer comida ao companheiro | Comida disponível, pet com fome | Fome saciada, lealdade aumentada |
| UC8_11 | Verificar Stats | Consultar estado e atributos do pet | Pet ativo | Interface stats visível |

```plantuml
@startuml
skinparam packageStyle rectangle
skinparam shadowing false

actor "Jogador" as player
actor "Pet" as pet

rectangle "Sistema de Pets" {
  usecase "Capturar Pet" as UC8_1
  usecase "Domesticar Pet" as UC8_2
  usecase "Nomear Pet" as UC8_3
  usecase "Comandar Pet" as UC8_4
  usecase "Ordenar Atacar" as UC8_5
  usecase "Ordenar Defender" as UC8_6
  usecase "Ordenar Caçar" as UC8_7
  usecase "Ordenar Seguir" as UC8_8
  usecase "Treinar Pet" as UC8_9
  usecase "Alimentar Pet" as UC8_10
  usecase "Verificar Stats" as UC8_11
}

player --> UC8_1
UC8_1 --> UC8_2
UC8_2 ..> UC8_3 : <<include>>

player --> UC8_4
UC8_4 ..> UC8_5 : <<extend>>
UC8_4 ..> UC8_6 : <<extend>>
UC8_4 ..> UC8_7 : <<extend>>
UC8_4 ..> UC8_8 : <<extend>>

player --> UC8_9
player --> UC8_10
player --> UC8_11

pet --> UC8_5 : executa
pet --> UC8_6 : executa
pet --> UC8_7 : executa

@enduml
```

#### 3.3.6.6 UC Sistema Save/Load e Metabolismo (RF09, RF02)

##### Descrições dos Casos de Uso

| ID | Caso de Uso | Descrição | Pré-condições | Pós-condições |
|----|-------------|-----------|---------------|---------------|
| UC9_1 | Guardar Jogo | Preservar estado atual do jogo | Jogo ativo, não em combate | Save criado com timestamp |
| UC9_2 | Save Manual | Jogador guarda progresso manualmente | Menu save acessível | Ficheiro save criado/atualizado |
| UC9_3 | Save Automático | Sistema guarda progresso periodicamente | Checkpoint alcançado ou timer | Save automático criado |
| UC9_4 | Carregar Save | Restaurar estado previamente guardado | Save válido existe | Jogo restaurado ao estado guardado |
| UC9_5 | Eliminar Save | Remover ficheiro de save | Save selecionado | Save permanentemente removido |
| UC2_8 | Monitorar Metabolismo | Sistema rastreia stats vitais | Personagem ativo | Stats atualizados continuamente |
| UC2_9 | Comer | Consumir alimento para saciar fome | Comida no inventário | Fome reduzida, possível buff |
| UC2_10 | Beber | Consumir líquido para saciar sede | Bebida disponível | Sede reduzida, stamina recuperada |
| UC2_11 | Descansar | Recuperar energia através de repouso | Local seguro, não em combate | Saúde/stamina regeneradas |
| UC2_12 | Verificar Stats | Consultar estado do metabolismo | Personagem ativo | UI stats visível |
| UC2_13 | Regenerar Stamina | Recuperação automática de stamina | Não em sprint, stamina < max | Stamina aumenta gradualmente |
| UC2_14 | Curar-se | Usar item médico ou habilidade | Item curativo ou skill disponível | HP restaurado parcial/totalmente |

```plantuml
@startuml
skinparam packageStyle rectangle
skinparam shadowing false

actor "Jogador" as player
actor "Sistema" as system

rectangle "Save/Load e Metabolismo" {
  usecase "Guardar Jogo" as UC9_1
  usecase "Save Manual" as UC9_2
  usecase "Save Automático" as UC9_3
  usecase "Carregar Save" as UC9_4
  usecase "Eliminar Save" as UC9_5
  
  usecase "Monitorar Metabolismo" as UC2_8
  usecase "Comer" as UC2_9
  usecase "Beber" as UC2_10
  usecase "Descansar" as UC2_11
  usecase "Verificar Stats" as UC2_12
  usecase "Regenerar Stamina" as UC2_13
  usecase "Curar-se" as UC2_14
}

player --> UC9_1
UC9_1 ..> UC9_2 : <<extend>>
system --> UC9_3

player --> UC9_4
player --> UC9_5

system --> UC2_8
UC2_8 --> UC2_12

player --> UC2_9
player --> UC2_10
player --> UC2_11

UC2_11 --> UC2_13
UC2_9 --> system : atualiza fome
UC2_10 --> system : atualiza sede
UC2_11 --> system : regenera saúde

player --> UC2_14

@enduml
```

### 3.3.7 Diagrama de Classes Principal

```plantuml
@startuml
skinparam classAttributeIconSize 0
skinparam shadowing false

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

class UMetabolismSystem {
  - float HungerRate
  - float ThirstRate
  - float HealthRegenRate
  + void UpdateHunger(float DeltaTime)
  + void UpdateThirst(float DeltaTime)
  + void ConsumeFood(FoodItem* Item)
  + float GetStaminaRegenBonus()
}

class UCombatSystem {
  - float BaseDamage
  - float AttackSpeed
  - ECombatStyle CurrentStyle
  + void PerformMeleeAttack()
  + void PerformRangedAttack()
  + void Block()
  + float CalculateDamage(AActor* Target)
}

class UInventoryComponent {
  - TArray<FInventorySlot> Items
  - int32 MaxSlots
  - float MaxWeight
  + bool AddItem(AItem* Item)
  + void RemoveItem(int32 SlotIndex)
  + float GetCurrentWeight()
}

class UCraftingSystem {
  - TArray<FRecipe> KnownRecipes
  - int32 CraftingLevel
  + bool CanCraft(FRecipe Recipe)
  + void CraftItem(FRecipe Recipe)
  + void LearnRecipe(FRecipe NewRecipe)
}

class APetCompanion {
  - FString PetName
  - EPetType Type
  - int32 Level
  + void FollowOwner()
  + void ExecuteCommand(EPetCommand Command)
  + void Hunt()
}

class AShip {
  - float HullHealth
  - int32 CannonCount
  - float MaxSpeed
  + void SetSail()
  + void FireCannons()
  + void RepairHull(float Amount)
}

ANassauCharacter "1" *-- "1" UMetabolismSystem
ANassauCharacter "1" *-- "1" UCombatSystem
ANassauCharacter "1" *-- "1" UInventoryComponent
ANassauCharacter "0..*" -- "0..*" APetCompanion
ANassauCharacter "0..1" -- "0..1" AShip
UCraftingSystem ..> UInventoryComponent : uses

@enduml
```

### 3.3.8 Diagrama de Sequência - Fluxo de Combate

```plantuml
@startuml
skinparam sequenceMessageAlign center

actor Player
participant "Input System" as Input
participant "Character Controller" as CC
participant "Combat System" as CS
participant "Animation System" as Anim
participant "Enemy AI" as Enemy
participant "Damage System" as DS
participant "Metabolism System" as MS

== Ataque do Jogador ==
Player -> Input: Press Attack
Input -> CC: ProcessAttackInput()
CC -> CS: InitiateAttack()

CS -> MS: CheckStamina()
alt Has Stamina > 10
    CS -> Anim: PlayAttackAnimation()
    CS -> CS: CreateHitBox()
    CS -> Enemy: CheckCollision()
    
    alt Hit Detected
        CS -> DS: CalculateDamage()
        DS -> Enemy: ApplyDamage(damage)
        Enemy -> Enemy: UpdateHealth()
        
        alt Enemy Defeated
            Enemy -> CC: GrantExperience()
            Enemy -> CC: DropLoot()
            Enemy -> Enemy: Destroy()
        else Enemy Survives
            Enemy -> Enemy: TriggerReaction()
        end
    else Miss
        CS -> Anim: PlayMissAnimation()
    end
    
    CS -> MS: ConsumeStamina(-15)
    MS -> MS: UpdateStamina()
else No Stamina
    CS -> CC: ShowWarning("Sem stamina!")
    CS -> MS: ApplyExhaustion()
    MS -> CC: ReduceMovementSpeed(50%)
    MS -> CC: ApplyDamage(-5)
    note over CC: Dano por exaustão
end

== Contra-Ataque Inimigo ==
Enemy -> CS: InitiateCounterAttack()
CS -> CS: CalculateHitChance()

alt Enemy Hits Player
    Enemy -> Anim: PlayEnemyAttack()
    Enemy -> DS: CalculateDamage()
    
    alt Player Blocking
        CS -> MS: CheckStamina()
        alt Has Stamina > 5
            DS -> DS: ReduceDamage(50%)
            MS -> MS: ConsumeStamina(-5)
            DS -> CC: ApplyDamage(reducedDamage)
        else No Stamina to Block
            DS -> CC: ApplyDamage(fullDamage)
            CC -> Anim: PlayStaggerAnimation()
        end
    else Not Blocking
        DS -> CC: ApplyDamage(fullDamage)
    end
    
    CC -> MS: UpdateHealth()
    
    alt Player Health <= 0
        CC -> CC: TriggerDeath()
        CC -> Anim: PlayDeathAnimation()
        CC -> CS: EndCombat()
    else Player Survives
        CC -> Anim: PlayHitReaction()
    end
else Enemy Misses
    Enemy -> Anim: PlayMissAnimation()
end

@enduml
```

### 3.3.9 Diagrama de Sequência - Sistema de Inventário e Crafting

```plantuml
@startuml
skinparam sequenceMessageAlign center
skinparam shadowing false

actor Player
participant "UI Manager" as UI
participant "Inventory System" as Inv
participant "Crafting System" as Craft
participant "Item Database" as ItemDB
participant "Character Stats" as Stats
participant "Save System" as Save

== Recolher Item ==
Player -> UI: Pressiona E (Interact)
UI -> Inv: PickupItem(itemID)
Inv -> Inv: CheckWeight()
Inv -> Inv: CheckSlotAvailable()

alt Espaço Disponível
    Inv -> ItemDB: GetItemData(itemID)
    ItemDB --> Inv: ItemProperties
    Inv -> Inv: AddToSlot(item)
    Inv -> Stats: UpdateWeight(+itemWeight)
    Inv -> UI: ShowNotification("Item recolhido")
    Inv -> Save: MarkDirty()
else Inventário Cheio
    Inv -> UI: ShowError("Inventário cheio")
end

== Craftar Item ==
Player -> UI: Abre Menu Craft (Tab)
UI -> Craft: RequestRecipeList()
Craft -> ItemDB: GetKnownRecipes(playerLevel)
ItemDB --> Craft: RecipeList[]

Player -> UI: Seleciona Receita
UI -> Craft: SelectRecipe(recipeID)
Craft -> ItemDB: GetRequirements(recipeID)
ItemDB --> Craft: Requirements[]

Craft -> Inv: CheckMaterials(requirements)
Inv -> Inv: VerifyQuantities()
Inv --> Craft: MaterialsAvailable(bool)

alt Materiais Suficientes
    Player -> UI: Confirma Craft
    UI -> Craft: ExecuteCraft()
    Craft -> Inv: ConsumeMaterials(requirements)
    Inv -> Stats: UpdateWeight(-materialsWeight)
    
    Craft -> Craft: PlayCraftAnimation()
    note over Craft: 2-5 segundos
    
    Craft -> ItemDB: CreateItem(resultID)
    ItemDB --> Craft: NewItem
    Craft -> Inv: AddItem(newItem)
    Inv -> Stats: UpdateWeight(+itemWeight)
    
    Craft -> UI: ShowSuccess("Item criado!")
    Craft -> Save: SaveProgress()
else Materiais Insuficientes
    Craft -> UI: ShowMissing(missingList)
end

@enduml
```

### 3.3.10 Diagrama de Sequência - Sistema Save/Load

```plantuml
@startuml
skinparam sequenceMessageAlign center
skinparam shadowing false

actor Player
participant "Menu System" as Menu
participant "Save Manager" as SaveMgr
participant "Game State" as GameState
participant "Character Data" as CharData
participant "Inventory System" as Inv
participant "Pet System" as Pet
participant "File System" as File
database "Save Files" as DB

== Save Manual ==
Player -> Menu: Acede Menu Save
Menu -> SaveMgr: RequestSave(manual)

SaveMgr -> SaveMgr: ValidateSaveConditions()
note right: Não em combate\nNão em cutscene

alt Pode Guardar
    SaveMgr -> GameState: GatherWorldState()
    GameState --> SaveMgr: WorldData
    
    SaveMgr -> CharData: SerializeCharacter()
    CharData -> CharData: PackageStats()
    CharData -> CharData: PackagePosition()
    CharData --> SaveMgr: CharacterBlob
    
    SaveMgr -> Inv: SerializeInventory()
    Inv -> Inv: CompressItems()
    Inv --> SaveMgr: InventoryBlob
    
    SaveMgr -> Pet: SerializePets()
    Pet --> SaveMgr: PetsBlob
    
    SaveMgr -> SaveMgr: CreateSavePackage()
    SaveMgr -> SaveMgr: AddTimestamp()
    SaveMgr -> SaveMgr: CalculateChecksum()
    
    SaveMgr -> File: WriteToDisk(saveData)
    File -> DB: Store(fileName, data)
    DB --> File: Success
    File --> SaveMgr: WriteComplete
    
    SaveMgr -> Menu: ShowConfirmation("Jogo Guardado")
else Não Pode Guardar
    SaveMgr -> Menu: ShowError("Impossível guardar agora")
end

== Load Game ==
Player -> Menu: Seleciona Save
Menu -> SaveMgr: RequestLoad(saveID)

SaveMgr -> File: ReadFromDisk(saveID)
File -> DB: Retrieve(saveID)
DB --> File: SaveData
File --> SaveMgr: RawData

SaveMgr -> SaveMgr: ValidateChecksum()
SaveMgr -> SaveMgr: CheckVersion()

alt Save Válido
    SaveMgr -> GameState: PrepareLoad()
    GameState -> GameState: ClearCurrentState()
    
    SaveMgr -> SaveMgr: DecompressData()
    
    SaveMgr -> CharData: RestoreCharacter(charBlob)
    CharData -> CharData: UnpackStats()
    CharData -> CharData: SetPosition()
    CharData --> SaveMgr: CharacterLoaded
    
    SaveMgr -> Inv: RestoreInventory(invBlob)
    Inv -> Inv: RebuildSlots()
    Inv -> Inv: ValidateItems()
    Inv --> SaveMgr: InventoryLoaded
    
    SaveMgr -> Pet: RestorePets(petsBlob)
    Pet -> Pet: SpawnPets()
    Pet --> SaveMgr: PetsLoaded
    
    SaveMgr -> GameState: RestoreWorld(worldData)
    GameState -> GameState: RebuildEnvironment()
    
    SaveMgr -> Menu: StartGame()
    Menu -> Player: FadeIn()
else Save Corrupto
    SaveMgr -> Menu: ShowError("Save corrupto")
    SaveMgr -> Menu: OfferBackup()
end

@enduml
```

### 3.3.11 Diagrama de Estados - Sistema de Movimento

```plantuml
@startuml
skinparam shadowing false

[*] --> Idle

Idle --> Walking : Move Input
Idle --> Jumping : Jump Input
Idle --> Crouching : Crouch Input

Walking --> Running : Hold Shift
Walking --> Idle : No Input
Walking --> Jumping : Jump
Walking --> Swimming : Enter Water

Running --> Sprinting : Double Shift
Running --> Walking : Release Shift

Sprinting --> Running : No Stamina
Sprinting --> Walking : Release Shift

Jumping --> Falling : Apex
Falling --> Landing : Ground
Landing --> Idle : Complete

Swimming --> Diving : Submerge
Swimming --> Walking : Exit Water
Diving --> Swimming : Surface
Diving --> Drowning : No Air

Crouching --> Sneaking : Move
Sneaking --> Crouching : Stop
Crouching --> Idle : Stand

Drowning --> Death : HP = 0
Death --> [*]

@enduml
```

### 3.3.10 Diagrama de Componentes

```plantuml
@startuml
skinparam component {
  BackgroundColor<<Core>> LightBlue
  BackgroundColor<<Gameplay>> LightGreen
  BackgroundColor<<UI>> LightYellow
  BackgroundColor<<Data>> LightGray
}

package "Nassau Gone Wild" {
  
  package "Presentation Layer" {
    component [Main Menu] <<UI>>
    component [Game UI] <<UI>>
  }
  
  package "Game Logic Layer" {
    component [Character System] <<Gameplay>>
    component [Metabolism System] <<Gameplay>>
    component [Combat System] <<Gameplay>>
    component [Crafting System] <<Gameplay>>
    component [Pet System] <<Gameplay>>
  }
  
  package "Core Services" {
    component [Inventory Manager] <<Core>>
    component [Save/Load System] <<Core>>
    component [Physics Engine] <<Core>>
  }
  
  package "Data Layer" {
    database "Game Data" <<Data>>
  }
}

' Primary connections
[Main Menu] --> [Save/Load System]
[Game UI] --> [Character System]
[Game UI] --> [Save/Load System]
[Character System] --> [Combat System]
[Character System] --> [Physics Engine]
[Character System] --> [Metabolism System]
[Crafting System] --> [Inventory Manager]
[Pet System] --> [Character System]

' Data persistence
[Save/Load System] --> "Game Data"
[Inventory Manager] --> "Game Data"

@enduml
```

### 3.3.11 Diagrama de Base de Dados (Modelo ER)

```plantuml
@startuml
skinparam linetype ortho
skinparam shadowing false

entity "Player" as player {
  * player_id : UUID <<PK>>
  --
  username : VARCHAR(50)
  email : VARCHAR(100)
  password_hash : VARCHAR(255)
  created_at : TIMESTAMP
  last_login : TIMESTAMP
  is_active : BOOLEAN
}

entity "Character" as character {
  * character_id : UUID <<PK>>
  --
  player_id : UUID <<FK>>
  character_name : VARCHAR(50)
  level : INT
  experience : INT
  skill_points : INT
  created_at : TIMESTAMP
  last_played : TIMESTAMP
  position_x : FLOAT
  position_y : FLOAT
  position_z : FLOAT
}

entity "CharacterStats" as stats {
  * stats_id : UUID <<PK>>
  --
  character_id : UUID <<FK>>
  max_health : FLOAT
  current_health : FLOAT
  max_stamina : FLOAT
  current_stamina : FLOAT
  strength : INT
  agility : INT
  intelligence : INT
}

entity "Metabolism" as metabolism {
  * metabolism_id : UUID <<PK>>
  --
  character_id : UUID <<FK>>
  hunger : FLOAT (0-100)
  thirst : FLOAT (0-100)
  temperature : FLOAT
  last_update : TIMESTAMP
}

entity "Inventory" as inventory {
  * inventory_id : UUID <<PK>>
  --
  character_id : UUID <<FK>>
  max_slots : INT
  max_weight : FLOAT
  current_weight : FLOAT
}

entity "InventorySlot" as inv_slot {
  * slot_id : UUID <<PK>>
  --
  inventory_id : UUID <<FK>>
  item_id : UUID <<FK>>
  slot_position : INT
  quantity : INT
  is_equipped : BOOLEAN
}

entity "Item" as item {
  * item_id : UUID <<PK>>
  --
  item_name : VARCHAR(100)
  item_type : ENUM
  description : TEXT
  weight : FLOAT
  base_value : INT
  max_stack : INT
  is_consumable : BOOLEAN
  durability : FLOAT
  icon_path : VARCHAR(255)
}

entity "Weapon" as weapon {
  * weapon_id : UUID <<PK>>
  --
  item_id : UUID <<FK>>
  damage : FLOAT
  attack_speed : FLOAT
  weapon_type : ENUM
  ammo_type : VARCHAR(50)
  range : FLOAT
}

entity "Recipe" as recipe {
  * recipe_id : UUID <<PK>>
  --
  recipe_name : VARCHAR(100)
  result_item_id : UUID <<FK>>
  result_quantity : INT
  crafting_time : FLOAT
  required_level : INT
  category : VARCHAR(50)
}

entity "RecipeIngredient" as recipe_ing {
  * ingredient_id : UUID <<PK>>
  --
  recipe_id : UUID <<FK>>
  item_id : UUID <<FK>>
  quantity_required : INT
}

entity "Pet" as pet {
  * pet_id : UUID <<PK>>
  --
  owner_id : UUID <<FK>>
  pet_name : VARCHAR(50)
  species : VARCHAR(50)
  level : INT
  experience : INT
  loyalty : FLOAT
  health : FLOAT
  is_active : BOOLEAN
}

entity "PetAbility" as pet_ability {
  * ability_id : UUID <<PK>>
  --
  ability_name : VARCHAR(100)
  description : TEXT
  damage : FLOAT
  cooldown : FLOAT
}

entity "PetAbilities" as pet_abilities {
  * pet_ability_id : UUID <<PK>>
  --
  pet_id : UUID <<FK>>
  ability_id : UUID <<FK>>
  unlock_level : INT
}

entity "SaveGame" as save {
  * save_id : UUID <<PK>>
  --
  character_id : UUID <<FK>>
  save_name : VARCHAR(100)
  save_date : TIMESTAMP
  play_time : INT
  world_state : BLOB
  is_autosave : BOOLEAN
  save_version : VARCHAR(10)
}

entity "CombatLog" as combat {
  * log_id : UUID <<PK>>
  --
  character_id : UUID <<FK>>
  enemy_type : VARCHAR(100)
  damage_dealt : FLOAT
  damage_taken : FLOAT
  combat_result : ENUM
  timestamp : TIMESTAMP
}

entity "CraftingHistory" as crafting {
  * craft_id : UUID <<PK>>
  --
  character_id : UUID <<FK>>
  recipe_id : UUID <<FK>>
  crafted_at : TIMESTAMP
  success : BOOLEAN
}

' Relationships
player ||--o{ character : "creates"
character ||--|| stats : "has"
character ||--|| metabolism : "has"
character ||--|| inventory : "owns"
inventory ||--o{ inv_slot : "contains"
inv_slot }o--|| item : "holds"
item ||--o| weapon : "can be"
recipe }o--|| item : "produces"
recipe ||--o{ recipe_ing : "requires"
recipe_ing }o--|| item : "uses"
character ||--o{ pet : "owns"
pet ||--o{ pet_abilities : "has"
pet_abilities }o--|| pet_ability : "knows"
character ||--o{ save : "has"
character ||--o{ combat : "logs"
character ||--o{ crafting : "records"

@enduml
```

#### Descrição das Tabelas Principais

##### Tabelas de Identidade
- **Player**: Dados de autenticação e conta do jogador
- **Character**: Personagem jogável com posição no mundo
- **CharacterStats**: Atributos e estatísticas do personagem
- **Metabolism**: Sistema de fome, sede e temperatura

##### Tabelas de Inventário
- **Inventory**: Container principal do inventário
- **InventorySlot**: Slots individuais com items
- **Item**: Definição base de todos os items
- **Weapon**: Especialização de items que são armas

##### Tabelas de Crafting
- **Recipe**: Receitas disponíveis no jogo
- **RecipeIngredient**: Ingredientes necessários para cada receita
- **CraftingHistory**: Histórico de items craftados

##### Tabelas de Pets
- **Pet**: Companheiros capturados
- **PetAbility**: Habilidades disponíveis
- **PetAbilities**: Relação entre pets e suas habilidades

##### Tabelas de Persistência
- **SaveGame**: Estados de jogo salvos
- **CombatLog**: Histórico de combates
- **CraftingHistory**: Histórico de crafting

#### Índices Recomendados

```sql
-- Índices para performance
CREATE INDEX idx_character_player ON Character(player_id);
CREATE INDEX idx_inventory_character ON Inventory(character_id);
CREATE INDEX idx_invslot_inventory ON InventorySlot(inventory_id);
CREATE INDEX idx_pet_owner ON Pet(owner_id);
CREATE INDEX idx_save_character ON SaveGame(character_id, save_date DESC);
CREATE INDEX idx_combat_character ON CombatLog(character_id, timestamp DESC);

-- Índices únicos
CREATE UNIQUE INDEX idx_player_email ON Player(email);
CREATE UNIQUE INDEX idx_character_name ON Character(character_name);
```

### 3.3.12 Conclusão do Desenho

A arquitetura proposta oferece:
- **Modularidade**: Sistemas independentes facilitam manutenção e expansão
- **Escalabilidade**: Estrutura preparada para adição de conteúdo futuro
- **Performance**: Separação clara entre lógica e apresentação
- **Manutenibilidade**: Código organizado seguindo padrões estabelecidos

Esta solução técnica responde diretamente aos requisitos identificados, garantindo uma base sólida para o desenvolvimento do Nassau Gone Wild.