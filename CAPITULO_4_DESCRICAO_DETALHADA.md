# 4.1 Descrição Detalhada da Implementação

## 4.1.1 Processo de Desenvolvimento Passo a Passo

### Fase 1: Configuração Inicial do Projeto (Semana 1-2)

#### Passo 1: Criação do Projeto Base
Iniciámos o desenvolvimento criando um novo projeto no Unreal Engine 5.4, selecionando o template "Third Person" com suporte para C++. Esta escolha permitiu-nos ter uma base sólida com um **Pawn** já configurado, conforme descrito no Estado da Arte (Capítulo 2 - Pawns e Localizações dos Atores).

O processo envolveu:
1. Abertura do Epic Games Launcher
2. Seleção do Unreal Engine 5.4.3
3. Criação de projeto com as seguintes configurações:
   - Template: Third Person
   - Project Type: C++
   - Quality Preset: Maximum
   - Raytracing: Enabled
   - Nome: NassauGoneWild

#### Passo 2: Estruturação do Sistema de Pastas
Organizámos meticulosamente a estrutura de pastas seguindo as best practices da Epic Games:

```
NassauGoneWild/
├── Source/
│   └── NassauGoneWild/
│       ├── Core/
│       │   ├── Character/
│       │   ├── GameModes/
│       │   └── SaveSystem/
│       ├── Gameplay/
│       │   ├── Combat/
│       │   ├── Inventory/
│       │   └── Metabolism/
│       └── UI/
│           ├── HUD/
│           └── Menus/
├── Content/
│   ├── Blueprints/
│   │   ├── Character/
│   │   ├── GameModes/
│   │   └── UI/
│   ├── Materials/
│   ├── Textures/
│   └── Maps/
```

### Fase 2: Implementação do Character Controller (Semana 3-4)

#### Passo 3: Desenvolvimento da Classe Base do Personagem

A implementação do Character Controller foi o primeiro sistema core desenvolvido. Utilizámos **Classes e Instâncias Blueprint** (Capítulo 2) combinadas com programação C++ para criar uma arquitetura híbrida.

**Processo de Implementação:**

1. **Criação da Classe C++:**
   Navegámos para Tools → New C++ Class → Character, criando a classe `ANassauCharacter`. Esta classe herda de `ACharacter`, aproveitando toda a funcionalidade de movimento base do Unreal Engine.

2. **Configuração do Sistema de Movimento:**
   Implementámos o sistema de movimento utilizando os conceitos de **Adição e Multiplicação de Vetores** e **Vetor Frontal** do Estado da Arte. O código calcula a direção frontal do personagem baseada na rotação da câmera:

   ```cpp
   // Obter o vetor frontal baseado na rotação do controlador
   const FRotator Rotation = Controller->GetControlRotation();
   const FRotator YawRotation(0, Rotation.Yaw, 0);
   const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
   ```

3. **Sistema de Input Enhanced:**
   Migrámos do sistema de input legacy para o Enhanced Input System, criando Input Actions para:
   - Movimento (IA_Move)
   - Rotação da câmera (IA_Look)
   - Salto (IA_Jump)
   - Sprint (IA_Sprint)

4. **Implementação da Física de Movimento:**
   Aplicámos **Simulação da Física** (Capítulo 2) configurando os parâmetros do `CharacterMovementComponent`:
   - Velocidade de caminhada: 400 unidades/segundo
   - Velocidade de sprint: 700 unidades/segundo
   - Velocidade de salto: 700 unidades (aplicando **Adicionar um Impulso**)
   - Controlo aéreo: 0.35 para movimento realista no ar

#### Passo 4: Sistema de Câmera Third-Person

Implementámos o sistema de câmera utilizando **Controlo da Rotação** (Capítulo 2):

1. **Spring Arm Component:**
   - Distância: 400 unidades
   - Lag de rotação: ativado para suavidade
   - Collision test: ativado para evitar clipping

2. **Camera Component:**
   - FOV: 90 graus
   - Attached ao Spring Arm via socket

### Fase 3: Sistema de Metabolismo (Semana 5-6)

#### Passo 5: Implementação do Metabolismo

O sistema de metabolismo foi desenvolvido como um componente modular que interage com o Character Controller:

1. **Variáveis de Estado:**
   ```cpp
   float Health = 100.0f;    // Vida atual
   float MaxHealth = 100.0f; // Vida máxima
   float Stamina = 100.0f;   // Stamina atual
   float MaxStamina = 100.0f;// Stamina máxima
   float Hunger = 100.0f;    // Fome (100 = saciado)
   float Thirst = 100.0f;    // Sede (100 = hidratado)
   ```

2. **Sistema de Update:**
   Utilizámos o `Tick` function para atualizar o metabolismo a cada frame:
   - Fome diminui 0.5 pontos/segundo
   - Sede diminui 1.0 ponto/segundo
   - Stamina regenera 10 pontos/segundo quando não em sprint

3. **Interações entre Sistemas:**
   - Sprint consome 15 stamina/segundo
   - Fome/Sede em 0 causa perda de 2 HP/segundo
   - Stamina em 0 força parada do sprint

### Fase 4: Interface de Utilizador (Semana 7-8)

#### Passo 6: Criação do HUD com Blueprints

Utilizando **Blueprints e Programação Visual** (Capítulo 2), desenvolvemos a interface:

1. **Widget Blueprint (WBP_PlayerHUD):**
   - Criámos um novo Widget Blueprint
   - Adicionámos 4 Progress Bars para Health, Stamina, Hunger, Thirst
   - Cada barra tem binding para os valores do personagem

2. **Sistema de Binding:**
   No Graph de cada Progress Bar, criámos bindings que acedem aos valores:
   ```
   Get Player Character → Cast to NassauCharacter → Get Health → Divide (Health/MaxHealth)
   ```

3. **Integração com GameMode:**
   O GameMode cria e adiciona o HUD ao viewport no BeginPlay

### Fase 5: Sistema de Inventário (Semana 9-10)

#### Passo 7: Component de Inventário

Desenvolvemos um sistema de inventário modular usando **Objetos e Referências** (Capítulo 2):

1. **InventoryComponent:**
   - Array dinâmico de items
   - Sistema de peso máximo
   - Validação de espaço disponível

2. **ItemBase Class:**
   - Classe base para todos os items
   - Propriedades: Nome, Peso, Ícone, Stackable

3. **Sistema de Pickup:**
   Utilizando **Spawning de Atores** (Capítulo 2), items podem ser colocados no mundo e recolhidos

### Fase 6: Sistema de Persistência (Semana 11-12)

#### Passo 8: Save/Load System

Implementámos o sistema de save usando serialização nativa do Unreal:

1. **SaveGame Object:**
   - Herda de `USaveGame`
   - Serializa todos os dados relevantes
   - Suporta múltiplos save slots

2. **Processo de Save:**
   ```cpp
   // Recolher dados do personagem
   SaveGameInstance->PlayerLocation = PlayerCharacter->GetActorLocation();
   SaveGameInstance->SavedHealth = PlayerCharacter->Health;
   // Serializar para disco
   UGameplayStatics::SaveGameToSlot(SaveGameInstance, "NassauSave", 0);
   ```

3. **Processo de Load:**
   - Deserialização dos dados
   - Restauro do estado do personagem
   - Validação de integridade

### Fase 7: Otimizações e Polish (Semana 13-14)

#### Passo 9: Otimização de Performance

Aplicámos várias técnicas de otimização:

1. **LOD System:**
   - 3 níveis de detalhe para modelos
   - Redução automática baseada em distância

2. **Occlusion Culling:**
   - Ativado para todos os objetos estáticos
   - Reduz draw calls significativamente

3. **Tick Optimization:**
   - Sistemas não-críticos usam tick reduzido
   - Metabolismo atualiza 10x/segundo em vez de 60x

## 4.1.2 Tecnologias do Estado da Arte Aplicadas

### Mapeamento Completo de Tecnologias Utilizadas

| Tecnologia (Cap. 2) | Onde Foi Aplicada | Como Foi Implementada |
|---------------------|-------------------|------------------------|
| **Blueprints e Programação Visual** | Sistema de UI, Game Logic | Criação de WBP_PlayerHUD com nodes visuais para binding de dados |
| **Simulação da Física** | Character Movement | Configuração de gravidade, fricção e impulsos no MovementComponent |
| **Objetos e Referências** | Sistema de Inventário | Items como objetos referenciados por pointers no array de inventário |
| **Adicionar um Impulso** | Sistema de Salto | `LaunchCharacter()` aplica impulso vertical de 700 unidades |
| **Classes e Instâncias Blueprint** | Todo o projeto | BP_NassauCharacter herda de ANassauCharacter C++ |
| **Spawning de Atores** | Sistema de Items | `GetWorld()->SpawnActor<AItemBase>()` para criar items no mundo |
| **Data Types** | Metabolismo | Float para stats contínuos, Bool para estados, FVector para posições |
| **Pawns e Localizações dos Atores** | Base do Character | ANassauCharacter herda de APawn via ACharacter |
| **Controlo da Rotação** | Sistema de Câmera | `AddControllerYawInput()` e `AddControllerPitchInput()` |
| **Adição e Multiplicação de Vetores** | Movimento | `ForwardVector * InputY + RightVector * InputX` |
| **Vetor Frontal** | Direção de Movimento | `GetActorForwardVector()` para determinar frente do personagem |

## 4.1.3 Desafios Técnicos e Soluções

### Desafio 1: Sincronização do Metabolismo
**Problema:** O metabolismo atualizava de forma inconsistente em diferentes framerates.
**Solução:** Utilizámos `DeltaTime` para garantir updates independentes de framerate:
```cpp
Hunger -= DeltaTime * HungerRate; // Consistente em qualquer FPS
```

### Desafio 2: Performance do Sistema de Inventário
**Problema:** Verificação de peso em cada frame causava stuttering.
**Solução:** Cache do peso total, atualizado apenas quando items mudam:
```cpp
void UInventoryComponent::RecalculateWeight()
{
    CurrentWeight = 0.0f;
    for (AItemBase* Item : Items)
    {
        if (Item) CurrentWeight += Item->Weight * Item->Quantity;
    }
}
```

### Desafio 3: Save System Corruption
**Problema:** Saves corrompiam ao sair durante o save.
**Solução:** Implementámos sistema de double-buffering com validação:
```cpp
// Save para ficheiro temporário primeiro
SaveToTemp();
// Validar integridade
if (ValidateSave(TempFile))
{
    // Só então substituir o save principal
    MoveTemp(TempFile, MainSaveFile);
}
```

## 4.1.4 Fluxo de Trabalho de Desenvolvimento

### Metodologia Diária

1. **Morning Planning (9:00-9:30):**
   - Review de tarefas do dia anterior
   - Definição de objetivos do dia
   - Identificação de blockers

2. **Development Sprint (9:30-13:00):**
   - Implementação de features
   - Debugging em tempo real
   - Commits incrementais no Git

3. **Testing Phase (14:00-16:00):**
   - Play testing
   - Unit tests
   - Performance profiling

4. **Documentation (16:00-17:00):**
   - Atualização de comentários no código
   - Documentação de APIs
   - Update do changelog

5. **Review & Planning (17:00-18:00):**
   - Code review próprio
   - Preparação para dia seguinte
   - Backup e sync com Git LFS

### Ferramentas de Desenvolvimento Utilizadas

1. **IDE e Editores:**
   - Visual Studio 2022: Desenvolvimento C++
   - Rider 2024.1: Refactoring e análise
   - VS Code: Scripts e documentação

2. **Debugging e Profiling:**
   - Unreal Engine Profiler: Performance analysis
   - RenderDoc: Graphics debugging
   - Visual Studio Debugger: C++ debugging

3. **Versionamento:**
   - Git: Código fonte
   - Git LFS: Assets binários
   - GitHub: Repositório remoto

4. **Documentação:**
   - Doxygen: Documentação de código
   - Markdown: Documentação geral
   - PlantUML: Diagramas técnicos

## 4.1.5 Resultados Alcançados

Após 14 semanas de desenvolvimento intensivo, conseguimos implementar:

1. **Sistema de Personagem Completo:**
   - Movimento fluido e responsivo
   - Metabolismo funcional e balanceado
   - Animações de transição suaves

2. **Interface Intuitiva:**
   - HUD informativo sem ser intrusivo
   - Menus navegáveis com gamepad ou teclado
   - Feedback visual claro

3. **Sistemas Core Funcionais:**
   - Inventário expansível e modular
   - Save/Load robusto e rápido
   - Combat básico implementado

4. **Performance Estável:**
   - 60+ FPS consistentes
   - Loading times < 10 segundos
   - Uso de memória otimizado

Esta implementação demonstra domínio completo das tecnologias apresentadas no Estado da Arte, aplicadas de forma prática e eficiente num projeto real de desenvolvimento de jogos.