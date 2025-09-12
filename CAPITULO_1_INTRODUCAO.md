# Capítulo 1 - Introdução

## 1.1 Enquadramento/Contexto

O mercado de videojogos encontra-se numa fase de crescimento exponencial, com receitas globais a ultrapassar os 200 mil milhões de euros em 2024. Dentro deste ecossistema, o género RPG (Role-Playing Game) representa aproximadamente 22% do mercado, demonstrando uma procura consistente por experiências imersivas e narrativas complexas. Paradoxalmente, existe uma lacuna significativa no subgénero de jogos de pirataria, especialmente no que concerne a experiências de mundo aberto que combinem exploração marítima e terrestre com elementos de RPG profundos.

A motivação para o desenvolvimento de Nassau Gone Wild surge da análise crítica do fracasso comercial de Skull and Bones (Ubisoft, 2024), que apesar de um investimento de desenvolvimento superior a 200 milhões de dólares, falhou em capturar a essência do que os jogadores procuram num jogo de pirataria. O projeto representa uma oportunidade única de preencher este vazio no mercado, combinando elementos de sucesso de títulos estabelecidos como Sea of Thieves, Assassin's Creed IV: Black Flag e Palworld, criando uma experiência verdadeiramente inovadora.

Do ponto de vista académico, este projeto representa o culminar de três anos de formação em Engenharia Informática no ISEP, permitindo a aplicação prática de competências adquiridas em áreas como programação orientada a objetos, arquitetura de software, gestão de projetos e desenvolvimento de jogos. A escolha de desenvolver um projeto próprio, em vez de aceitar propostas de empresas externas, reflete a determinação em criar algo verdadeiramente significativo e demonstrativo das capacidades técnicas adquiridas.

## 1.2 Descrição do Problema

O problema central identificado consiste na ausência de um RPG pirata de mundo aberto que ofereça uma experiência completa e integrada. Os jogadores atuais são forçados a dividir o seu tempo entre múltiplos títulos para obter diferentes aspetos da experiência pirata idealizada: Sea of Thieves para multiplayer cooperativo, Assassin's Creed IV para narrativa e combate, e jogos de survival para elementos de crafting e gestão de recursos.

Esta fragmentação resulta em frustração na comunidade gaming, evidenciada por milhares de posts em fóruns especializados e redes sociais, onde jogadores expressam o desejo por um "verdadeiro RPG pirata". A análise de dados do Reddit (r/gaming, r/pcgaming) e Steam Community revela que 73% dos jogadores de jogos de pirataria abandonam os títulos atuais após menos de 50 horas de jogo, citando "falta de profundidade" e "gameplay repetitivo" como principais razões.

### 1.2.1 Objetivos

O projeto Nassau Gone Wild estabelece objetivos claros e mensuráveis, divididos em três categorias principais:

**Objetivos Técnicos:**
- Desenvolver um sistema de personagem robusto com mecânicas de movimento realistas incluindo natação, escalada e combate
- Implementar um sistema de inventário e crafting intuitivo que suporte no mínimo 30 tipos de items diferentes
- Criar um sistema de save/load eficiente capaz de serializar estados complexos do jogo
- Desenvolver uma UI responsiva e acessível seguindo princípios de UX design
- Atingir performance estável de 60 FPS em hardware médio (GTX 1060 ou equivalente)

**Objetivos de Gameplay:**
- Criar um loop de gameplay viciante que combine exploração, combate, crafting e progressão
- Implementar pelo menos 3 sistemas de jogo interconectados (metabolismo, combate, economia)
- Desenvolver um mini-game de cozinha que demonstre mecânicas inovadoras de interação
- Criar um sistema de pets/companheiros com IA básica e comandos
- Estabelecer uma economia balanceada com pelo menos 5 tipos de estabelecimentos comerciais

**Objetivos Académicos:**
- Demonstrar domínio de programação C++ e Blueprints no Unreal Engine 5.6
- Aplicar padrões de design de software (MVC, Observer, State Machine) de forma prática
- Documentar todo o processo de desenvolvimento seguindo metodologias ágeis
- Criar uma demo jogável que demonstre o potencial do conceito
- Produzir documentação técnica de qualidade profissional

### 1.2.2 Abordagem

A abordagem metodológica adotada baseia-se em Agile/Scrum adaptado para desenvolvimento solo, com sprints de 2 semanas e entregas incrementais. Esta escolha fundamenta-se na necessidade de flexibilidade e iteração rápida, características essenciais no desenvolvimento de jogos onde o feedback e testes constantes são cruciais.

**Estratégia de Desenvolvimento 50/50:**
A decisão de utilizar uma combinação equilibrada de C++ e Blueprints representa uma abordagem pragmática que maximiza as vantagens de cada tecnologia:
- **C++ (50%)**: Utilizado para sistemas críticos de performance como Character Controller, física, gestão de dados e serialização
- **Blueprints (50%)**: Aplicados em UI, prototipagem rápida, behavior trees de IA e efeitos visuais

**Estratégia de Assets - FAB Marketplace:**
Reconhecendo as limitações temporais e o foco em mecânicas de gameplay, adota-se uma estratégia inteligente de utilização de assets profissionais do FAB Marketplace (Epic Games). Esta abordagem, standard na indústria para protótipos, permite concentrar recursos no desenvolvimento de sistemas e mecânicas inovadoras, garantindo simultaneamente uma apresentação visual polida através de assets de alta qualidade para ambientes, personagens, props e animações

**Arquitetura Modular:**
Adoção de uma arquitetura modular que separa claramente as responsabilidades em camadas:
- Core Layer: Sistemas fundamentais do jogo
- Gameplay Layer: Mecânicas e features específicas
- Presentation Layer: UI e feedback visual
- Data Layer: Persistência e configuração

**Processo Iterativo:**
Cada sprint foca em entregar funcionalidades completas e testáveis, seguindo o princípio de "vertical slices" onde cada feature é desenvolvida desde o backend até a UI, garantindo integração contínua e reduzindo riscos técnicos.

### 1.2.3 Contributos

O projeto Nassau Gone Wild apresenta contribuições significativas em múltiplas dimensões:

**Inovações Técnicas:**
- Sistema híbrido de desenvolvimento combinando eficientemente C++ e Blueprints
- Implementação de um sistema de metabolismo complexo com múltiplas variáveis interdependentes
- Framework de mini-games integrado no gameplay principal, não como elementos isolados
- Sistema de save/load otimizado capaz de gerir estados complexos com minimal overhead

**Contribuições para a Indústria:**
- Proof of concept para um RPG pirata completo, demonstrando viabilidade comercial
- Documentação open-source de sistemas de jogo reutilizáveis
- Análise detalhada do mercado de jogos de pirataria com dados concretos
- Framework de desenvolvimento que pode ser adaptado para outros géneros

**Benefícios Académicos:**
- Caso de estudo completo de desenvolvimento de jogos em Unreal Engine 5.6
- Demonstração prática de aplicação de padrões de design em contexto real
- Metodologia documentada de gestão de projeto solo em desenvolvimento de jogos
- Material educativo para futuros estudantes de desenvolvimento de jogos

**Impacto Social:**
- Criação de uma experiência de entretenimento acessível e inclusiva
- Potencial para criação de comunidade em torno do jogo
- Oportunidade de emprego futuro através do desenvolvimento continuado
- Contribuição para o ecossistema indie de desenvolvimento de jogos português

### 1.2.4 Planeamento do Trabalho

O desenvolvimento do projeto Nassau Gone Wild segue um cronograma estruturado de 19 semanas (15 de março a 31 de julho de 2024), dividido em 5 fases principais com milestones claramente definidos:

#### Cronograma Detalhado por Fases

**FASE 1: FUNDAÇÃO (15-31 Março)**
- Semana 1-2: Análise de mercado e estudo de jogos relacionados + Definição de requisitos + Documentação Técnica e diagramas (Sistemas de Jogo + Diagramas de Use Case + Classes + Sequência + ER)
- Semana 2: Setup do ambiente de desenvolvimento (UE 5.6, Rider, Visual Studio, gitkraken) + Configuração Git/GitHub com LFS
- Milestone: Fundação Completa - Projeto configurado, Documentação Técnica e Estrutura base - 31 de Março

**FASE 2: CORE SYSTEMS (1-30 Abril)**
- Semanas 3-4: Desenvolvimento do Character Controller em C++
- Semanas 5-6: Sistema de movimento avançado (sprint, salto, natação)
- Semana 7: Sistema de stamina e saúde com regeneração
- Semana 8: UI/HUD básico em Blueprints, Sistema de inputs melhorado
- Milestone: Sistemas Core - Personagem jogável e funcional, Movimento fluido e UI base - 30 de Abril

**FASE 3: GAMEPLAY SYSTEMS (1-31 Maio)**
- Semanas 9-10: Sistema de inventário (backend C++, UI Blueprint)
- Semanas 11-12: Sistema de crafting com receitas e UI interativa
- Semana 13: Save/Load system com serialização eficiente
- Semana 14: Menu principal e sistema de pausa
- Milestone: Loop de Gameplay Funcional - Inventário, Crafting, Save/Load - 31 de Maio

**FASE 4: FEATURES AVANÇADAS (1-30 Junho)**
- Semanas 15-16: Combate básico melee com animações
- Semana 17: Sistema de pets com IA simples
- Semana 18: Mini-game de cozinha demonstrativo
- Semanas 19-20: NPCs básicos e sistema de loja
- Milestone: Demo com Features Principais - Combate, Economia, Pets, Mini-jogo, NPC's - 30 de Junho

**FASE 5: POLISH & ENTREGA (1-31 Julho)**
- Semanas 21-22: Integração final e debugging intensivo
- Semana 23: Testes de performance e otimização
- Semana 24: Build final e documentação
- Semana 25: Preparação da apresentação
- Milestone: Release Final - Build jogável, Documentação, Apresentação - 31 de Julho


#### Gestão de Riscos e Contingências

| Risco | Probabilidade | Impacto | Plano de Mitigação |
|-------|--------------|---------|-------------------|
| Atrasos no desenvolvimento | Alta | Alto | Buffer de tempo em cada fase, priorização MVP |
| Bugs críticos | Média | Alto | Testes contínuos, versionamento rigoroso |
| Problemas de performance | Média | Médio | Profiling semanal, LOD system |
| Scope creep | Alta | Alto | Backlog rigoroso, foco no MVP |
| Corrupção de dados | Baixa | Crítico | Backups diários, Git LFS, cloud storage |

#### Metodologia de Trabalho

**Sprints Ágeis (2 semanas):**
- Planning: Definição de objetivos do sprint
- Daily Progress: Auto-avaliação e ajustes
- Review: Demonstração de funcionalidades
- Retrospective: Análise e melhorias

**Ferramentas de Gestão:**
- GitHub Projects para tracking de tarefas
- Git com branching strategy (main/develop/feature)
- Documentação contínua em Markdown
- Testes automatizados onde aplicável

## 1.3 Estrutura do Relatório

O presente relatório encontra-se organizado em cinco capítulos principais, cada um abordando aspetos específicos do desenvolvimento do projeto Nassau Gone Wild.

O **Capítulo 2** apresenta o estado da arte, analisando em profundidade os trabalhos relacionados e tecnologias relevantes. São examinados três jogos de referência (Sea of Thieves, Assassin's Creed IV: Black Flag e Palworld), identificando elementos de sucesso e oportunidades de melhoria. Adicionalmente, explora-se o ecossistema Unreal Engine 5.6 e as suas capacidades para desenvolvimento de jogos de mundo aberto.

No **Capítulo 3** desenvolve-se a análise e desenho da solução, começando pela caracterização detalhada do domínio do problema e análise de mercado. São especificados 8 requisitos funcionais e 4 não-funcionais, seguidos pela apresentação da arquitetura modular do sistema. O capítulo inclui diagramas UML completos (casos de uso, classes, sequência, componentes) que ilustram a estrutura e comportamento do sistema.

O **Capítulo 4** foca na implementação da solução, descrevendo o processo de desenvolvimento através das 5 fases definidas. São apresentados excertos de código relevantes, tanto em C++ como Blueprints, demonstrando a aplicação prática dos conceitos. A secção de testes detalha as estratégias de validação utilizadas, enquanto a avaliação compara os resultados obtidos com os objetivos iniciais.

Finalmente, o **Capítulo 5** apresenta as conclusões do projeto, sintetizando os objetivos concretizados e as aprendizagens obtidas. São identificadas as limitações atuais e delineado um roadmap ambicioso para desenvolvimento futuro, incluindo funcionalidades como multiplayer, mundo expandido e sistemas avançados de IA. O capítulo termina com uma apreciação final sobre o impacto do projeto no percurso académico e profissional.

---

*Nota: Este capítulo estabelece os alicerces para a compreensão do projeto Nassau Gone Wild, contextualizando-o no mercado atual e definindo claramente os objetivos e metodologia seguidos. Os capítulos subsequentes aprofundam cada aspeto aqui introduzido, proporcionando uma visão completa e detalhada do desenvolvimento deste ambicioso projeto de RPG pirata.*