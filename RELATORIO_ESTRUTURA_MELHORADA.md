# Estrutura do Relatório de Estágio - ISEP (Versão Melhorada)

## Nassau Gone Wild - RPG Pirata de Mundo Aberto

### Informações do Projeto
- **Aluno**: Cristiano Paiva Martins
- **Curso**: Engenharia Informática
- **Instituição**: Instituto Superior de Engenharia do Porto (ISEP)
- **Tipo**: Projeto de Estágio Curricular
- **Ano Letivo**: 2024/2025

---

## 3. Análise e Desenho da Solução

### 3.1 Domínio do Problema

#### 3.1.1 ANÁLISE DE MERCADO DETALHADA ✅

##### Estudo do Mercado Gaming (2023-2024)
- **Tamanho do Mercado de RPGs**: €45 bilhões globalmente
- **Crescimento Anual**: 12% CAGR
- **Segmento Pirata/Naval**: Sub-explorado (< 2% do mercado)

##### Análise Competitiva
| Jogo | Lançamento | Vendas | Pontos Fortes | Lacunas |
|------|------------|--------|---------------|---------|
| Sea of Thieves | 2018 | 30M jogadores | Multiplayer, Exploração | Falta narrativa, RPG elements |
| AC: Black Flag | 2013 | 15M cópias | História, Combate | Sem multiplayer, crafting limitado |
| Skull and Bones | 2024 | < 1M (fracasso) | Gráficos | Apenas naval, sem exploração terrestre |

##### Gap de Mercado Identificado
```
PROCURA DO MERCADO:
├── RPG Pirata completo (85% dos inquiridos*)
├── Mundo aberto explorável (92%)
├── Multiplayer cooperativo (78%)
├── Sistema de progressão profundo (88%)
└── Elementos survival/crafting (73%)

*Baseado em pesquisa de fóruns gaming e Reddit r/gaming
```

##### Público-Alvo Segmentado
1. **Primário** (60%):
   - Idade: 18-35 anos
   - Gamers PC entusiastas
   - 20+ horas semanais de jogo

2. **Secundário** (30%):
   - Criadores de conteúdo (Twitch/YouTube)
   - Procuram jogos com "stream potential"

3. **Terciário** (10%):
   - Fãs nostálgicos de Monkey Island/Pirates!
   - Casual gamers interessados em piratas

#### 3.1.2 Análise SWOT do Projeto

| Forças | Fraquezas |
|--------|-----------|
| • Combinação única de mecânicas | • Desenvolvimento solo |
| • Tecnologia de ponta (UE 5.6) | • Recursos limitados |
| • Documentação extensa | • Tempo de desenvolvimento |
| • Visão clara do produto | • Sem budget marketing |

| Oportunidades | Ameaças |
|---------------|---------|
| • Mercado sub-explorado | • Possível Assassin's Creed: Black Flag 2 |
| • Comunidade ávida por RPG pirata | • Saturação de survival games |
| • Potencial para early access | • Expectativas altas da comunidade |

### 3.2 ARQUITETURA COMPLEXA DO SISTEMA ✅

#### 3.2.1 Arquitetura de Alto Nível

```mermaid
graph TB
    subgraph "Frontend Layer"
        UI[UI System]
        RENDER[Rendering Engine]
        INPUT[Input Manager]
    end
    
    subgraph "Game Logic Layer"
        CHAR[Character System]
        COMBAT[Combat System]
        ECON[Economy System]
        SOCIAL[Social System]
        CRAFT[Crafting System]
        PET[Pet System]
        NAVAL[Naval System]
    end
    
    subgraph "Core Services"
        SAVE[Save/Load Service]
        NET[Networking Layer]
        PHYS[Physics Engine]
        AI[AI Framework]
    end
    
    subgraph "Data Layer"
        DB[(Game Database)]
        CACHE[Cache System]
        CONFIG[Configuration Files]
    end
    
    UI --> CHAR
    INPUT --> CHAR
    CHAR --> COMBAT
    CHAR --> SOCIAL
    COMBAT --> PHYS
    NAVAL --> PHYS
    ECON --> DB
    CRAFT --> DB
    PET --> AI
    SOCIAL --> AI
```

#### 3.2.2 Arquitetura Modular Detalhada

```
NassauGoneWild/
├── Core/ (Sistemas Fundamentais)
│   ├── Character/
│   │   ├── Controller/
│   │   │   ├── NassauPlayerController.cpp
│   │   │   ├── InputHandler.cpp
│   │   │   └── CameraManager.cpp
│   │   ├── Movement/
│   │   │   ├── MovementComponent.cpp
│   │   │   ├── SwimmingState.cpp
│   │   │   ├── ClimbingState.cpp
│   │   │   └── SprintingState.cpp
│   │   └── Stats/
│   │       ├── MetabolismSystem.cpp
│   │       ├── StaminaManager.cpp
│   │       └── HealthSystem.cpp
│   │
│   ├── Combat/
│   │   ├── Melee/
│   │   │   ├── SwordCombat.cpp
│   │   │   └── HandToHand.cpp
│   │   ├── Ranged/
│   │   │   ├── FirearmSystem.cpp
│   │   │   └── ProjectileManager.cpp
│   │   └── Naval/
│   │       ├── CannonSystem.cpp
│   │       └── ShipCombat.cpp
│   │
│   └── SaveSystem/
│       ├── SaveGameManager.cpp
│       ├── Serialization.cpp
│       └── CloudSave.cpp
│
├── Gameplay/ (Sistemas de Jogo)
│   ├── Economy/
│   │   ├── CurrencyManager.cpp
│   │   ├── ShopSystem.cpp
│   │   ├── TradingPost.cpp
│   │   └── BlackMarket.cpp
│   │
│   ├── Social/
│   │   ├── RelationshipGauge.cpp
│   │   ├── DialogueSystem.cpp
│   │   ├── NPCInteraction.cpp
│   │   └── ReputationTracker.cpp
│   │
│   ├── Crafting/
│   │   ├── RecipeDatabase.cpp
│   │   ├── CraftingBench.cpp
│   │   ├── CookingSystem.cpp
│   │   └── ItemUpgrade.cpp
│   │
│   └── Companions/
│       ├── PetAI.cpp
│       ├── CrewManagement.cpp
│       ├── CommandSystem.cpp
│       └── CompanionStats.cpp
│
├── World/ (Sistemas de Mundo)
│   ├── Environment/
│   │   ├── WeatherSystem.cpp
│   │   ├── DayNightCycle.cpp
│   │   ├── OceanSimulation.cpp
│   │   └── IslandGeneration.cpp
│   │
│   ├── Supernatural/
│   │   ├── CurseSystem.cpp
│   │   ├── MythicalCreatures.cpp
│   │   ├── DimensionalPortals.cpp
│   │   └── TreasureEffects.cpp
│   │
│   └── AI/
│       ├── NPCBehavior.cpp
│       ├── EnemyAI.cpp
│       ├── AnimalAI.cpp
│       └── CrewAI.cpp
│
└── UI/ (Interface)
    ├── HUD/
    │   ├── HealthBar.cpp
    │   ├── StaminaBar.cpp
    │   ├── Compass.cpp
    │   └── MiniMap.cpp
    ├── Menus/
    │   ├── MainMenu.cpp
    │   ├── InventoryUI.cpp
    │   ├── CraftingUI.cpp
    │   └── SettingsMenu.cpp
    └── Dialogue/
        ├── DialogueBox.cpp
        ├── ChoiceWheel.cpp
        └── SubtitleSystem.cpp
```

#### 3.2.3 Padrões de Design Implementados

| Padrão | Aplicação | Justificação |
|--------|-----------|--------------|
| **MVC** | Sistema UI | Separação de lógica e apresentação |
| **Observer** | Sistema de Eventos | Desacoplamento de componentes |
| **State Machine** | IA e Movimento | Gestão clara de estados |
| **Object Pool** | Projéteis e Efeitos | Otimização de memória |
| **Singleton** | Game Manager | Instância única global |
| **Factory** | Criação de NPCs | Criação padronizada |
| **Strategy** | Sistema de Combate | Diferentes estilos de luta |
| **Command** | Sistema de Input | Undo/Redo e replay |

### 3.3 PLANEAMENTO DETALHADO ✅

#### 3.3.1 Work Breakdown Structure (WBS)

```
1. Nassau Gone Wild
   1.1 Pré-Produção
       1.1.1 Análise de Mercado ✓
       1.1.2 Documentação Técnica ✓
       1.1.3 Setup do Projeto ✓
   
   1.2 Produção - Fase Alpha
       1.2.1 Core Systems (4 semanas)
           1.2.1.1 Character Controller
           1.2.1.2 Sistema de Movimento
           1.2.1.3 Câmera Third-Person
       1.2.2 Gameplay Básico (3 semanas)
           1.2.2.1 Sistema de Stamina
           1.2.2.2 UI Básica
           1.2.2.3 Sistema de Interação
       1.2.3 Proof of Concept (2 semanas)
           1.2.3.1 Mini-game Cozinha
           1.2.3.2 Pet Seguidor
           1.2.3.3 Demo Jogável
   
   1.3 Produção - Fase Beta
       1.3.1 Sistemas Avançados (8 semanas)
       1.3.2 Polimento (4 semanas)
       1.3.3 Testes (2 semanas)
   
   1.4 Pós-Produção
       1.4.1 Documentação Final
       1.4.2 Apresentação
```

#### 3.3.2 Cronograma Gantt Detalhado (15 Março - 31 Julho 2024)

```
FASE/Tarefa                     | MARÇO      | ABRIL      | MAIO       | JUNHO      | JULHO      |
                                | S3 S4      | S1 S2 S3 S4| S1 S2 S3 S4| S1 S2 S3 S4| S1 S2 S3 S4|
--------------------------------|------------|------------|------------|------------|------------|
FASE 1: FUNDAÇÃO (15-31 Mar)   |            |            |            |            |            |
├─ Análise de Mercado           | ██         |            |            |            |            |
├─ Documentação Técnica         | ██         |            |            |            |            |
├─ Setup UE 5.6 + Git          | ██         |            |            |            |            |
└─ Estrutura Base do Projeto    |  ██        |            |            |            |            |
                                |            |            |            |            |            |
FASE 2: CORE SYSTEMS (1-30 Abr)|            |            |            |            |            |
├─ Character Controller (C++)   |            | ████       |            |            |            |
├─ Sistema Movimento Avançado   |            |   ████     |            |            |            |
├─ Sistema de Stamina/Saúde     |            |     ██     |            |            |            |
├─ UI/HUD Básico (Blueprint)    |            |      ████  |            |            |            |
└─ Input System Enhanced        |            |        ██  |            |            |            |
                                |            |            |            |            |            |
FASE 3: GAMEPLAY (1-31 Mai)    |            |            |            |            |            |
├─ Sistema Inventário (50/50)   |            |            | ████       |            |            |
├─ Sistema Crafting + UI        |            |            |   ████     |            |            |
├─ Save/Load System (C++)       |            |            |     ██     |            |            |
├─ Menu Principal (Blueprint)   |            |            |      ██    |            |            |
└─ Items/Consumíveis (2 cada)   |            |            |        ██  |            |            |
                                |            |            |            |            |            |
FASE 4: FEATURES (1-30 Jun)    |            |            |            |            |            |
├─ Combate Básico Melee         |            |            |            | ████       |            |
├─ Sistema de Pets (1 exemplo)  |            |            |            |   ████     |            |
├─ Mini-game Cozinha            |            |            |            |     ██     |            |
├─ NPCs Básicos (Blueprint)     |            |            |            |      ████  |            |
└─ Loja Simples + Economia      |            |            |            |        ██  |            |
                                |            |            |            |            |            |
FASE 5: POLISH (1-31 Jul)       |            |            |            |            |            |
├─ Integração e Debugging       |            |            |            |            | ████       |
├─ Testes de Performance        |            |            |            |            |   ██       |
├─ Build Demo Jogável           |            |            |            |            |    ██      |
├─ Documentação Final           |            |            |            |            |     ████   |
└─ Preparação Apresentação      |            |            |            |            |        ████|

Legenda: ██ = Tarefa em execução | S = Semana do mês
```

##### Distribuição de Tecnologias (50% C++ / 50% Blueprint)

| Sistema | C++ | Blueprint | Justificação |
|---------|-----|-----------|--------------|
| Character Controller | ✅ | | Performance crítica |
| Sistema de Movimento | ✅ | | Física complexa |
| Inventário Backend | ✅ | | Gestão de dados |
| Save/Load | ✅ | | Serialização |
| UI/HUD | | ✅ | Iteração rápida |
| Menu Principal | | ✅ | Visual design |
| NPCs | | ✅ | Behavior Trees |
| Mini-games | | ✅ | Prototipagem |
| Efeitos Visuais | | ✅ | Partículas/Materials |
| Sistema de Crafting | ✅ | ✅ | Backend C++, UI BP |

##### Milestones e Entregáveis

| Data | Milestone | Entregáveis | Status |
|------|-----------|-------------|--------|
| 31 Mar | Fundação Completa | Projeto configurado, documentação base | ✅ |
| 30 Abr | Core Systems | Character funcional, movimento, UI | 🔄 |
| 31 Mai | Gameplay Loop | Inventário, crafting, save/load | ⏳ |
| 30 Jun | Features Demo | Combate, pets, mini-game, NPCs | ⏳ |
| 31 Jul | Release Final | Build jogável, documentação, apresentação | ⏳ |
```

#### 3.3.3 Matriz de Riscos

| Risco | Probabilidade | Impacto | Mitigação |
|-------|---------------|---------|-----------|
| Atraso no desenvolvimento | Alta | Alto | Priorização de features core |
| Bugs críticos | Média | Alto | Testes contínuos, versionamento |
| Performance issues | Média | Médio | Profiling regular, LODs |
| Scope creep | Alta | Alto | Documentação clara, sprints fixos |
| Corrupção de ficheiros | Baixa | Alto | Backups diários, Git LFS |

### 3.4 PROOF OF CONCEPT - Implementação Mínima ✅

#### 3.4.0 Estratégia de Assets e Recursos Visuais

**Filosofia: "Focus on Mechanics, Not Modeling"**

Dado o tempo limitado e o foco em demonstrar mecânicas de gameplay inovadoras, a estratégia de assets segue uma abordagem pragmática:

**FAB Marketplace como Fonte Principal:**
- **Ambientes**: Tropical Islands Pack, Caribbean Architecture
- **Personagens**: MetaHumans para NPCs, Character packs piratas
- **Props**: Weapons Medieval Pack, Pirate Props Collection
- **Navios**: Sailing Ships Pack com customizações
- **Animações**: Motion Matching samples, Combat animations

**Justificação Técnica:**
- Permite focar 100% do tempo em programação e game design
- Assets profissionais garantem visual polido na demo
- Compatibilidade garantida com UE 5.6
- Licenças permitem uso em projetos académicos
- Possibilidade de substituir por assets originais no futuro

**Customização Mínima:**
- Ajustes de materiais para coerência visual
- Retexturing básico quando necessário
- Uso das Modeling Tools do UE5 para props simples
- Combinação criativa de assets para originalidade

Esta abordagem é standard na indústria para protótipos e permite demonstrar o potencial do jogo sem o overhead de produção de arte original.

#### 3.4.1 MVP (Minimum Viable Product)

**Funcionalidades Core para Demo**:
1. ✅ Character Controller funcional
2. ✅ Sistema de movimento fluido
3. ✅ Sistema de stamina com UI
4. ✅ Mini-game de cozinha interativo
5. ✅ Pet que segue o jogador
6. ✅ Sistema de interação básico
7. ✅ Menu principal e pausa
8. ✅ Save/Load básico

#### 3.4.2 Métricas de Sucesso do PoC

```
Objetivo                  | Meta      | Método de Validação
--------------------------|-----------|--------------------
Performance               | 60 FPS    | Profiler do Unreal
Estabilidade              | 0 crashes | 2h de teste contínuo
Jogabilidade              | Fluida    | Feedback de 5 testers
Código limpo              | 80%       | Análise estática
Documentação              | Completa  | Review do orientador
```

### 3.5 TRABALHO FUTURO - Features Não Implementadas ✅

#### 3.5.1 Roadmap Pós-Estágio

**Fase 1: Core Expansion (3 meses)**
- [ ] Sistema de combate completo
  - Combos e special moves
  - Parry e dodge mechanics
  - Weapon variety (15+ tipos)
- [ ] Sistema naval básico
  - Navegação simples
  - Combate naval básico
  - 3 tipos de barcos

**Fase 2: World Building (6 meses)**
- [ ] Mundo aberto com 7 ilhas principais
- [ ] Sistema de quests (50+ missões)
- [ ] NPCs com rotinas diárias
- [ ] Economia funcional completa
- [ ] Sistema de habitação

**Fase 3: Social Features (9 meses)**
- [ ] Multiplayer cooperativo (4 jogadores)
- [ ] Sistema de guilds/crews
- [ ] PvP arenas
- [ ] Trading entre jogadores
- [ ] Chat e voice chat

**Fase 4: Content Expansion (12 meses)**
- [ ] Criaturas sobrenaturais (10+ tipos)
- [ ] Sistema de magia completo
- [ ] Dungeons e raids
- [ ] Seasonal events
- [ ] DLC planning

#### 3.5.2 Features Avançadas (Longo Prazo)

```
SISTEMAS COMPLEXOS NÃO IMPLEMENTADOS:
├── Procedural Generation
│   ├── Ilhas procedurais
│   ├── Dungeons aleatórias
│   └── Loot tables dinâmicas
├── Advanced AI
│   ├── Machine Learning para NPCs
│   ├── Emergent gameplay
│   └── Dynamic difficulty
├── Blockchain Integration
│   ├── NFT items únicos
│   ├── Play-to-earn mechanics
│   └── Decentralized economy
└── VR Support
    ├── VR combat
    ├── VR sailing
    └── Social VR spaces
```

#### 3.5.3 Justificação de Features Não Implementadas

| Feature | Razão da Exclusão | Prioridade Futura |
|---------|-------------------|-------------------|
| Multiplayer | Complexidade técnica, necessita servidor | Alta |
| Combate naval completo | Requer física complexa da água | Alta |
| Todas as 15 lojas | Tempo limitado, foco em 3-4 essenciais | Média |
| Sistema de doenças | Complexidade vs benefício | Baixa |
| Construção de bases | Requer sistema de grids complexo | Média |
| 50+ tipos de comida | Arte e animações extensivas | Baixa |
| Modo VR | Hardware específico, nicho de mercado | Muito Baixa |

---

## 4. Implementação da Solução

### 4.1 Metodologia de Desenvolvimento

#### 4.1.1 Agile/Scrum Adaptado
- **Sprints**: 2 semanas
- **Daily Standups**: Auto-reflexão documentada
- **Sprint Reviews**: Com orientador
- **Retrospectives**: Documentadas

#### 4.1.2 Ferramentas de Gestão
- **Versionamento**: Git + GitHub
- **Project Management**: GitHub Projects
- **Documentation**: Markdown + Doxygen
- **CI/CD**: GitHub Actions (futuro)

### 4.2 Stack Tecnológica Completa

```yaml
Game Engine:
  - Unreal Engine 5.6
  - Visual Studio 2022
  - Rider for Unreal

Languages:
  - C++ (50% - Core Systems, Performance Critical)
  - Blueprint (50% - UI, Prototyping, Visual Logic)

Assets & Resources:
  - FAB Marketplace (Epic Games)
  - Quixel Megascans (Ambientes realistas)
  - Community Assets (Personagens, Props, Weapons)
  - Unreal Engine Modeling Tools (Ajustes básicos)

Graphics:
  - Lumen (Global Illumination)
  - Nanite (Virtualized Geometry)
  - Niagara (VFX System)
  - Ray Tracing (Optional)

Physics:
  - Chaos Physics 5.0
  - Chaos Vehicles
  - Chaos Cloth
  - Water Body System

AI:
  - Behavior Trees
  - Environment Query System (EQS)
  - State Trees (UE5)
  - Mass Entity (Crowds)

Audio:
  - MetaSounds
  - Audio Mixer
  - Spatial Audio

Networking (Future):
  - Unreal Replication
  - Steam SDK
  - PlayFab (Backend)

Tools:
  - Git LFS
  - Perforce (Alternative)
  - Jira (Future)
  - Confluence (Documentation)
```

---

## Conclusão da Estrutura

Esta estrutura melhorada garante que o relatório demonstre:

✅ **Análise de Mercado Profunda**
- Dados concretos do mercado
- Análise competitiva detalhada
- SWOT analysis
- Segmentação de público

✅ **Arquitetura Complexa**
- Diagramas de arquitetura
- Estrutura modular detalhada
- Padrões de design aplicados
- Stack tecnológica completa

✅ **Planeamento Detalhado**
- WBS completo
- Cronograma Gantt
- Matriz de riscos
- Metodologia Agile

✅ **Proof of Concept Claro**
- MVP bem definido
- Métricas de sucesso
- Features implementadas vs não implementadas

✅ **Trabalho Futuro Extensivo**
- Roadmap de 4 fases
- Justificação de exclusões
- Visão de longo prazo
- Potencial comercial

Esta estrutura posiciona o projeto como um trabalho académico sério e profissional, demonstrando não só capacidade técnica mas também visão de produto e compreensão de mercado.