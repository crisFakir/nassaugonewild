# Estrutura do Relatório de Estágio - ISEP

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

#### 3.1.1 Contexto de Mercado
- **Lacuna no Mercado**: Ausência de um RPG pirata completo que combine elementos de múltiplos jogos de sucesso
- **Tentativas Falhadas**: Skull and Bones (Ubisoft) - focado apenas em combate naval
- **Público-Alvo**: 
  - Gamers de PC
  - Criadores de conteúdo
  - Fãs de jogos de pirataria e mundo aberto

#### 3.1.2 Análise de Jogos de Referência
1. **Sea of Thieves**
   - Exploração cooperativa
   - Sistema de tesouros
   - Combate corpo a corpo

2. **Assassin's Creed IV: Black Flag**
   - Narrativa histórica imersiva
   - Gráficos realistas
   - Sistema de navegação complexo

3. **Palworld**
   - Sistema de crafting
   - Companheiros/Pets
   - Construção de bases
   - Multiplayer

#### 3.1.3 Proposta de Valor
Combinação única de:
- Survival RPG em terceira pessoa
- Mundo aberto nas Caraíbas
- Elementos sobrenaturais
- Sistema social complexo
- Economia dinâmica

### 3.2 Requisitos Funcionais e Não Funcionais

#### 3.2.1 Requisitos Funcionais

**RF01 - Sistema de Personagem**
- Criação e customização de personagem
- Sistema de metabolismo (fome, sede, saúde, stamina)
- Progressão de habilidades

**RF02 - Sistema de Combate**
- Combate corpo a corpo (espadas, facas)
- Combate à distância (armas de fogo)
- Combate naval

**RF03 - Sistema de Navegação**
- Navegação marítima com física realista
- Exploração terrestre (a pé, cavalo, carroça)
- Descoberta de ilhas

**RF04 - Sistema de Economia**
- Múltiplas moedas (ouro, prata, bronze, diamantes)
- 15+ tipos de estabelecimentos comerciais
- Sistema de trabalho e profissões

**RF05 - Sistema Social**
- Gauge de relacionamento (10 níveis)
- Interações complexas com NPCs
- Sistema de reputação

**RF06 - Sistema de Crafting**
- Criação de items
- Melhorias de equipamento
- Construção de bases

**RF07 - Sistema de Pets/Companheiros**
- Captura e treino
- Comandos (atacar, defender, caçar)
- Evolução de habilidades

**RF08 - Sistema Sobrenatural**
- Maldições e bênçãos
- Criaturas míticas (Kraken, etc.)
- Poções e feitiços

#### 3.2.2 Requisitos Não Funcionais

**RNF01 - Performance**
- 60 FPS estáveis em hardware recomendado
- Tempo de carregamento < 30 segundos
- Suporte para Ray Tracing

**RNF02 - Usabilidade**
- Interface intuitiva
- Tutorial integrado
- Controlos customizáveis

**RNF03 - Compatibilidade**
- Windows 10/11
- DirectX 12
- Unreal Engine 5.6

**RNF04 - Escalabilidade**
- Suporte para futuras expansões
- Sistema modular
- Multiplayer preparado

### 3.3 Desenho da Solução

#### 3.3.1 Arquitetura do Sistema

```
Nassau Gone Wild/
├── Core Systems/
│   ├── Character Controller
│   ├── Combat System
│   ├── Navigation System
│   └── Save System
├── Gameplay Systems/
│   ├── Economy Manager
│   ├── Social System
│   ├── Crafting System
│   └── Pet System
├── World Systems/
│   ├── Weather System
│   ├── Day/Night Cycle
│   ├── Ocean Physics
│   └── Island Generation
└── UI Systems/
    ├── HUD
    ├── Inventory
    ├── Dialogue
    └── Menus
```

#### 3.3.2 Tecnologias Utilizadas
- **Motor**: Unreal Engine 5.6
- **Linguagens**: C++, Blueprint Visual Scripting
- **Renderização**: Lumen, Nanite, Ray Tracing
- **Física**: Chaos Physics Engine
- **IA**: State Machines, Behavior Trees
- **Versionamento**: Git + Git LFS

#### 3.3.3 Padrões de Design
- **MVC** para UI
- **Observer** para eventos
- **State Machine** para IA e animações
- **Object Pool** para otimização

---

## 4. Implementação da Solução

### 4.1 Descrição da Implementação

#### 4.1.1 Fase 1 - Fundação (Atual)
- [✓] Setup do projeto Unreal Engine
- [✓] Estrutura de pastas
- [✓] Documentação inicial
- [ ] Character Controller básico
- [ ] Sistema de movimento

#### 4.1.2 Fase 2 - Sistemas Core
- [ ] Sistema de combate básico
- [ ] UI fundamental (HUD, inventário)
- [ ] Sistema de save/load
- [ ] Ciclo dia/noite

#### 4.1.3 Fase 3 - Gameplay
- [ ] Sistema de crafting simples
- [ ] Pet seguidor básico
- [ ] Mini-game de cozinha
- [ ] Interações com NPCs

### 4.2 Testes

#### 4.2.1 Testes Unitários
- Testes de movimento do personagem
- Validação de inputs
- Sistema de dano

#### 4.2.2 Testes de Integração
- Fluxo completo de combate
- Sistema de save/load
- Transições de cena

#### 4.2.3 Testes de Performance
- FPS em diferentes configurações
- Uso de memória
- Tempos de carregamento

#### 4.2.4 Testes de Usabilidade
- Feedback de utilizadores
- Análise de controlos
- Clareza da UI

### 4.3 Avaliação da Solução

#### 4.3.1 Métricas de Sucesso
- **Técnicas**:
  - Performance estável
  - Ausência de bugs críticos
  - Código modular e reutilizável

- **Gameplay**:
  - Mecânicas funcionais
  - Progressão clara
  - Feedback positivo

#### 4.3.2 Comparação com Objetivos
- Análise de requisitos cumpridos
- Identificação de desvios
- Justificação de alterações

---

## 5. Conclusões

### 5.1 Objetivos Concretizados

#### 5.1.1 Objetivos Técnicos
- Domínio do Unreal Engine 5.6
- Implementação de sistemas complexos
- Gestão de projeto de grande escala

#### 5.1.2 Objetivos Académicos
- Aplicação de conhecimentos teóricos
- Desenvolvimento de competências práticas
- Documentação profissional

#### 5.1.3 Objetivos Pessoais
- Criação de portfolio
- Experiência em game development
- Preparação para mercado de trabalho

### 5.2 Limitações e Trabalho Futuro

#### 5.2.1 Limitações Atuais
- **Tempo**: Prazo limitado do estágio
- **Recursos**: Desenvolvimento individual
- **Escopo**: Necessidade de priorização de features

#### 5.2.2 Trabalho Futuro

**Curto Prazo (3-6 meses)**:
- Sistema de combate naval completo
- Multiplayer básico
- Mais tipos de inimigos

**Médio Prazo (6-12 meses)**:
- Sistema de construção completo
- Economia balanceada
- Questline principal

**Longo Prazo (12+ meses)**:
- Mundo procedural
- Servidor dedicado
- Lançamento comercial

### 5.3 Apreciação Final

#### 5.3.1 Aprendizagens
- Gestão de projetos complexos
- Desenvolvimento iterativo
- Importância da documentação

#### 5.3.2 Desafios Superados
- Curva de aprendizagem do Unreal Engine
- Gestão de scope creep
- Otimização de performance

#### 5.3.3 Impacto do Projeto
- Contribuição para o portfolio
- Demonstração de capacidades técnicas
- Base para projeto comercial futuro

---

## Anexos Sugeridos

### Anexo A - Diagramas UML
- Diagrama de Classes
- Diagrama de Sequência
- Diagrama de Atividades
- Diagrama de Estados

### Anexo B - Screenshots e Mockups
- Capturas de ecrã do jogo
- Mockups de UI
- Concept art

### Anexo C - Código Relevante
- Snippets de código importantes
- Algoritmos chave
- Blueprints complexos

### Anexo D - Métricas e Estatísticas
- Gráficos de performance
- Estatísticas de desenvolvimento
- Análise de código

### Anexo E - Manual de Utilizador
- Controlos
- Guia de início rápido
- FAQ

---

## Notas para o Desenvolvimento do Relatório

### Dicas de Escrita:
1. **Usar tempo verbal apropriado**:
   - Passado para trabalho realizado
   - Presente para descrições técnicas
   - Futuro para trabalho planeado

2. **Incluir elementos visuais**:
   - Diagramas UML
   - Screenshots
   - Gráficos de performance
   - Tabelas comparativas

3. **Referenciar adequadamente**:
   - Documentação do Unreal Engine
   - Papers sobre game design
   - Análises de mercado

4. **Manter foco académico**:
   - Justificar decisões técnicas
   - Demonstrar aplicação de teoria
   - Evidenciar pensamento crítico

### Ferramentas Recomendadas:
- **UML**: PlantUML, Draw.io
- **Gráficos**: Excel, Python (matplotlib)
- **Screenshots**: OBS Studio, ShareX
- **Escrita**: LaTeX (para formatação profissional)

### Estrutura de Páginas Sugerida:
- Resumo: 1 página
- Introdução: 2-3 páginas
- Análise e Desenho: 15-20 páginas
- Implementação: 20-25 páginas
- Conclusões: 5-7 páginas
- Anexos: Conforme necessário
- **Total**: ~50-60 páginas