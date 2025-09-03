# Sistemas de Jogo Detalhados - Nassau Gone Wild

## ⛵ Loja de Barcos e Peças

### Tipos de Barcos
| Barco | Preço | Velocidade | Canhões | Tripulação | Requisitos |
|-------|-------|------------|---------|------------|------------|
| Jangada | 500 ouro | Lenta | 0 | 1-2 | Nenhum |
| Escuna | 5,000 ouro | Média | 4 | 3-6 | Reputação 10 |
| Bergantim | 15,000 ouro | Rápida | 8 | 8-15 | Reputação 30 |
| Fragata | 35,000 ouro | Média | 16 | 20-30 | Reputação 50 |
| Galeão | 75,000 ouro | Lenta | 32 | 40-60 | Reputação 75 |
| Navio Lendário | 150,000 ouro | Muito Rápida | 40 | 50-80 | Reputação 100 |

### Melhorias e Peças
| Melhoria | Efeito | Preço |
|----------|--------|-------|
| Velas Reforçadas | +20% velocidade | 2,000 ouro |
| Casco Blindado | +50% HP | 5,000 ouro |
| Canhões Melhorados | +30% dano | 3,500 ouro |
| Leme Aprimorado | +25% manobrabilidade | 1,500 ouro |
| Porão Expandido | +100% capacidade carga | 4,000 ouro |
| Bandeira Intimidadora | +10% chance fuga inimiga | 800 ouro |

## 🍺 Sistema de Pubs/Saloons

### Interações com NPCs
- **Sistema de Pedidos**:
  - Interagir com empregados ou no balcão
  - Menu dinâmico com preços variáveis
  - Pedidos chegam à mesa/balcão pelas mãos dos empregados
  - Animações detalhadas de servir

### Mini-games de Consumo
- **Comer**:
  - Puzzles de timing para comer adequadamente
  - Performance afeta recuperação de stats
  - Possibilidade de "espalhafato" baseado em performance
  
- **Beber**:
  - Mini-game de equilíbrio ao beber
  - Acumulação de embriaguez
  - Efeitos visuais progressivos (visão turva, dupla)

### Sistema de Trabalho em Pubs
- **Cozinha**:
  - **Grelhar Carnes**: 
    - Bife: Sequência de botões para virar
    - Frango: Rotação constante no espeto
    - Peixe: Timing delicado para não desfazer
    - Bacon: Atenção ao óleo quente
  - **Outros Pratos**:
    - Sopas: Mexer periodicamente, adicionar temperos
    - Assados: Controlar temperatura do forno
    - Saladas: Cortar ingredientes (mini-game de precisão)
    - Sobremesas: Decoração e apresentação
  - **Multi-tasking**: Gerir múltiplos pratos simultaneamente
  - **Timing**: Evitar queimar ou servir cru
  - **Montagem**: Juntar ingredientes no prato
  
- **Bar**:
  - Encher copos com precisão
  - Misturar bebidas (shaker mini-game)
  - Servir clientes no tempo certo
  - Limpar copos e mesas

### Estados Alterados
- **Embriaguez**:
  - Níveis progressivos (ligeiro → moderado → severo → blackout)
  - Afeta: movimento cambaleante, visão turva, combate impreciso
  - Recuperação gradual ou instantânea com poções
  
- **Fumar/Drogas**:
  - Efeitos visuais únicos por substância
  - Buffs temporários (percepção aumentada, força, etc.)
  - Debuffs subsequentes (ressaca, vício)
  - Possibilidade de overdose

## 💼 Sistema de Trabalhos e Profissões

### Trabalhos Disponíveis
| Profissão | Local | Salário/Dia | Requisitos | Gameplay |
|-----------|-------|-------------|------------|----------|
| Cozinheiro | Pubs/Tabernas | 50-150 ouro | Skill culinária | Mini-games de cozinha |
| Bartender | Pubs/Saloons | 40-120 ouro | Carisma | Servir e socializar |
| Guarda | Cidade/Porto | 60-180 ouro | Combate | Patrulhar, prender criminosos |
| Médico | Hospital/Clínica | 80-250 ouro | Inteligência | Diagnosticar, tratar pacientes |
| Pescador | Porto/Mar | 30-200 ouro | Nenhum | Mini-game de pesca |
| Minerador | Minas | 40-150 ouro | Força | Extrair minérios |
| Mercador | Mercado | 50-300 ouro | Negociação | Compra e venda |
| Entertainer | Bordel/Pub | 70-200 ouro | Carisma | Música, dança, conversa |
| Fazendeiro | Fazenda | 35-100 ouro | Nenhum | Plantar, colher, cuidar animais |
| Construtor | Estaleiro | 55-160 ouro | Força | Construir/reparar navios |

### Progressão Profissional
- **Nível 1**: Aprendiz (salário base)
- **Nível 2**: Trabalhador (+25% salário)
- **Nível 3**: Especialista (+50% salário)
- **Nível 4**: Mestre (+100% salário)
- **Nível 5**: Lenda (+200% salário + bónus)

## 💕 Sistema de Relacionamento Social

### Gauge de Relacionamento Detalhado

```
NEGATIVO                    NEUTRO                    POSITIVO
←─────────────────────────────┼─────────────────────────────→
Arqui-inimigo              Indiferente                  Amor
   ↓                           ↓                          ↓
[-100]  [-75]  [-50]  [-25]  [0]  [+25]  [+50]  [+75]  [+100]
  ↑      ↑      ↑      ↑            ↑      ↑      ↑       ↑
Inimigo  │  Incompatível │      Empatia  Colega  Amigo  Confiança
         │               │
    Muito Negativo  Desconfiança
```

### Fatores que Afetam Relacionamento
- **Positivos**:
  - Conversas bem-sucedidas (+2 a +5)
  - Presentes apropriados (+5 a +10)
  - Ajuda em missões (+10 a +15)
  - Salvar de perigo (+20)
  - Compatibilidade de personalidade (multiplicador)
  
- **Negativos**:
  - Insultos ou grosseria (-5 a -10)
  - Roubo ou traição (-20 a -50)
  - Violência não provocada (-30)
  - Matar aliados/amigos (-100)

### Interações por Nível

| Nível | Interações Disponíveis |
|-------|------------------------|
| Arqui-inimigo | Apenas combate, insultos |
| Inimigo | Combate, discussão, negociação tensa |
| Incompatível | Conversa fria, comércio com penalidade |
| Desconfiança | Conversa cautelosa, comércio normal |
| Indiferente | Todas básicas (conversar, comerciar) |
| Empatia | + Cumprimentar, pequenos favores |
| Colega | + Apertar mão, missões conjuntas |
| Amigo | + Abraçar, partilhar refeições, ajuda |
| Confiança | + Confiar segredos, emprestar items |
| Amor | + Beijar, fazer amor, casar |

### Consequências de Ações Inadequadas
- **Beijar sem confiança**: Tapa (-10 relacionamento)
- **Proposta inadequada**: Queixa às autoridades
- **Insistência após recusa**: Perda permanente de reputação

## 🏠 Sistema de Habitação

### Tipos de Propriedades

| Tipo | Custo | Funcionalidades | Armazenamento |
|------|-------|-----------------|---------------|
| Quarto de Hotel | 50-200 ouro/noite | Cama, baú pequeno | 20 slots |
| Casa Pequena | 5,000 ouro | Cama, cozinha, 2 baús | 100 slots |
| Casa Média | 15,000 ouro | 3 quartos, cozinha, oficina | 250 slots |
| Mansão | 50,000 ouro | 6 quartos, todas estações | 500 slots |
| Base Construída | Variável | Customizável | Ilimitado |

### Funcionalidades Domésticas
- **Cozinha**: Preparar comida com bónus de qualidade
- **Oficina**: Craft com eficiência aumentada
- **Jardim**: Cultivar plantas/drogas
- **Armazém**: Guardar loot e recursos
- **Quarto**: Dormir para recuperar stats (2x mais rápido)

### Sistema de Chaves
- Criar cópias de chaves (custo: 100 ouro)
- Partilhar com jogadores/NPCs específicos
- Revogar acesso a qualquer momento
- Trancar/destrancar portas

## 🐾 Sistema de Pets/Companheiros

### Comandos de Pets
- **Atacar**: Ordenar ataque a inimigo específico
- **Defender**: Proteger o jogador ou aliado
- **Caçar**: Procurar animais selvagens para comida
- **Lootear**: Recolher items após combate
- **Explorar**: Procurar tesouros ou segredos
- **Ficar**: Permanecer em posição
- **Seguir**: Acompanhar o jogador

### Tipos de Pets
| Pet | Habilidade Especial | Onde Encontrar |
|-----|-------------------|----------------|
| Papagaio | Avisa de perigos, repete conversas | Lojas de animais |
| Macaco | Rouba items, alcança lugares altos | Ilhas tropicais |
| Cão | Fareja tesouros, combate leal | Cidades |
| Gato | Visão noturna, caça ratos | Navios/Portos |
| Águia | Reconhecimento aéreo | Montanhas |
| Cobra | Veneno em combate | Selvas |

## 👥 Sistema de Tripulação

### Hierarquia do Navio
1. **Capitão** (jogador ou partilhado)
2. **Primeiro Imediato** (gestão automática)
3. **Navegador** (bónus de velocidade)
4. **Artilheiro** (melhora combate naval)
5. **Médico** (cura tripulação)
6. **Cozinheiro** (moral da tripulação)
7. **Marinheiros** (manutenção geral)

### Atributos de Tripulantes
- **Lealdade**: 0-100 (afeta chance de motim)
- **Habilidade**: 1-10 (eficiência no trabalho)
- **Moral**: Afetada por comida, pagamento, vitórias
- **Especialização**: Habilidades únicas

### Tripulantes Especiais (via tesouros abençoados)
- **Navegador Lendário**: +50% velocidade naval
- **Artilheiro Mestre**: Tiros críticos
- **Médico Milagroso**: Cura instantânea
- **Cozinheiro Gourmet**: Buffs permanentes de comida

## 💀 Sistema Sobrenatural

### Criaturas Sobrenaturais
| Criatura | Localização | Recompensa | Dificuldade |
|----------|-------------|------------|-------------|
| Kraken | Alto mar | Tentáculos mágicos, tinta rara | Lendária |
| Sereia Rainha | Recifes profundos | Escamas douradas, canto hipnótico | Épica |
| Fantasma Pirata | Navios naufragados | Mapa do tesouro, moedas espectrais | Média |
| Leviatã | Abismo oceânico | Coração do mar, escamas impenetráveis | Mítica |
| Esqueletos Amaldiçoados | Ilhas perdidas | Ossos mágicos, armas antigas | Baixa |
| Espírito da Tempestade | Durante tempestades | Essência elemental | Alta |

### Zonas Dimensionais
- **Redemoinhos Místicos**: Aparecem aleatoriamente no mar
- **Portal para Outra Dimensão**: Transporte instantâneo mas perigoso
- **Mar dos Mortos**: Dimensão alternativa com tesouros únicos
- **Tempo Alterado**: Dia/noite invertidos, física diferente
- **Retorno**: Encontrar portal de saída ou completar desafio

### Tesouros Amaldiçoados

| Tesouro | Maldição | Duração | Efeito Colateral |
|---------|----------|---------|------------------|
| Moedas de Sangue | -1 HP/minuto | Até gastar tudo | Visão avermelhada |
| Cálice dos Mortos | Atrai fantasmas | 7 dias | Sussurros constantes |
| Mapa Maldito | Tempestades constantes | Até completar | Bússola confusa |
| Joia da Ganância | Tripulação rebelde | Enquanto possuída | Paranoia |
| Espada Fantasma | Drenar vida do usuário | Enquanto equipada | Mãos frias |

### Tesouros Abençoados

| Tesouro | Bênção | Duração | Efeito Colateral |
|---------|--------|---------|------------------|
| Amuleto da Sorte | +50% drop rate | 24 horas | Leve cansaço após uso |
| Anel da Vida | Regeneração 5 HP/min | Enquanto equipado | Brilho suave na mão |
| Bússola Dourada | Revela tesouros | 3 usos | Aquece ao encontrar tesouro |
| Talismã do Mar | Imune a tempestades | 7 dias | Cheiro de maresia |
| Coroa Pirata | +100 reputação | Permanente | Peso na cabeça |

### Poções e Elixires

| Poção | Efeito | Duração | Efeitos Colaterais |
|-------|--------|---------|-------------------|
| Força Brutal | +100% dano melee | 5 min | -25% precisão |
| Sangue de Sereia | Respirar debaixo d'água | 10 min | -10% velocidade |
| Visão Fantasma | Ver seres invisíveis | 3 min | Leve tontura |
| Elixir da Vida | +200 HP máximo | 1 hora | Sede moderada |
| Rum Mágico | Imune a dor | 2 min | Embriaguez leve |
| Visão de Falcão | Ver pegadas/rastos de tesouros | 15 min | Sensibilidade à luz |

## ⚖️ Sistema Legal e Criminal

### Níveis de Procurado

| Nível | Crime | Consequência | Duração |
|-------|-------|--------------|---------|
| 1⭐ | Roubo menor | Multa 100 ouro | 1 dia |
| 2⭐ | Briga/Agressão | Multa 500 ouro | 3 dias |
| 3⭐ | Roubo maior | Prisão 1 dia | 7 dias |
| 4⭐ | Assassinato | Prisão 3 dias | 14 dias |
| 5⭐ | Pirataria extrema | Caça permanente | Até pagar/cumprir |

### Sistema de Prisão
- **Fuga**: Mini-game de lockpicking ou suborno
- **Cumprir pena**: Passar tempo real (acelerado)
- **Trabalhos forçados**: Mini-games para reduzir pena
- **Fiança**: Pagar para sair (custo = nível × 1000)

## 💊 Sistema Médico

### Ferimentos e Doenças

| Condição | Sintomas | Tratamento |
|----------|----------|------------|
| Ferida Leve | -10% HP máximo | Ligadura |
| Ferida Grave | -30% HP, sangramento | Cirurgia + morfina |
| Fratura | -50% velocidade | Tala + repouso |
| Escorbuto | -5 HP/hora | Frutas cítricas |
| Malária | Febre, -50% stamina | Quinino |
| DST | -25% carisma, -10 HP/dia | Tratamento médico caro |

### Items Médicos

| Item | Uso | Preço |
|------|-----|-------|
| Ligadura | Parar sangramento | 10 ouro |
| Tala | Tratar fraturas | 25 ouro |
| Morfina | Analgésico forte | 50 ouro |
| Kit Médico | Múltiplos usos | 200 ouro |
| Antídoto | Curar venenos | 100 ouro |

## 🌿 Sistema de Cultivo e Drogas

### Plantas Cultiváveis

| Planta | Tempo Crescimento | Produto | Valor |
|--------|------------------|---------|-------|
| **Drogas** |
| Tabaco | 12 horas | Cigarros | 50 ouro/unidade |
| Ópio | 24 horas | Morfina/Droga | 200 ouro/unidade |
| Cannabis | 18 horas | Erva medicinal | 100 ouro/unidade |
| Coca | 30 horas | Estimulante | 300 ouro/unidade |
| Cogumelos Mágicos | 8 horas | Visão de Falcão | 150 ouro/unidade |
| **Legumes** |
| Batatas | 6 horas | Alimento básico | 10 ouro/unidade |
| Cenouras | 4 horas | +5 visão temporária | 15 ouro/unidade |
| Milho | 8 horas | Ingrediente rum | 20 ouro/unidade |
| Tomates | 5 horas | Ingrediente molhos | 12 ouro/unidade |
| **Frutas** |
| Laranjas | 10 horas | Cura escorbuto | 25 ouro/unidade |
| Bananas | 8 horas | +10 stamina | 18 ouro/unidade |
| Cocos | 12 horas | Água de coco (sede) | 30 ouro/unidade |
| Mangas | 9 horas | +5 HP regeneração | 22 ouro/unidade |
| **Especiarias** |
| Pimenta | 6 horas | Conservante/tempero | 40 ouro/unidade |
| Canela | 15 horas | Poções especiais | 60 ouro/unidade |
| Açúcar (cana) | 10 horas | Rum/doces | 35 ouro/unidade |

### Mercado Negro
- **Localizações secretas** em cada cidade
- **Preços flutuantes** baseados em oferta/procura
- **Risco de emboscada** por autoridades (20%)
- **Contactos especiais** desbloqueados com reputação

### Efeitos de Consumo e Vício

| Droga | Buff | Debuff | Vício | Sintomas de Abstinência |
|-------|------|--------|-------|------------------------|
| Tabaco | +10% foco | -5% stamina | Baixo | -5% foco, irritabilidade |
| Ópio | Imune a dor | -50% reflexos | Alto | -10 HP/hora, tremores |
| Cannabis | +25% regeneração | -20% velocidade | Médio | -15% regeneração, ansiedade |
| Coca | +100% stamina | Crash severo | Alto | -50% stamina máxima, depressão |
| Cogumelos | Visão de Falcão | Alucinações leves | Baixo | Visão turva ocasional |

### Sistema de Vício
- **Desenvolvimento**: Uso repetido aumenta tolerância e necessidade
- **Abstinência**: Stats drenam lentamente sem consumo (1-5 pontos/hora)
- **Tratamento**:
  - Redução gradual: Diminuir doses ao longo de dias
  - Substituição: Usar items alternativos (chás, ervas medicinais)
  - Tratamento médico: Pagar curandeiro para desintoxicação rápida
- **Items de Suporte**:
  - Chá calmante: Reduz sintomas de abstinência
  - Ervas medicinais: Repõe stats durante desmame
  - Tónicos especiais: Aceleram recuperação

## 🏪 Sistema de Negócios

### Tipos de Negócios Compráveis

| Negócio | Custo Inicial | Lucro/Dia | Requisitos |
|---------|---------------|-----------|------------|
| Taberna | 10,000 ouro | 100-500 | Reputação 25 |
| Loja de Armas | 20,000 ouro | 200-800 | Reputação 50 |
| Bordel | 30,000 ouro | 500-1500 | Reputação 40 |
| Destilaria | 15,000 ouro | 300-700 | Reputação 30 |
| Estaleiro | 50,000 ouro | 1000-3000 | Reputação 75 |
| Loja de Animais | 15,000 ouro | 150-600 | Reputação 35 |
| Loja de Roupas | 12,000 ouro | 100-400 | Reputação 20 |
| Penhor | 25,000 ouro | 300-1000 | Reputação 45 |
| Hotel | 35,000 ouro | 400-1200 | Reputação 55 |

### Gestão de Negócio
- **Contratar funcionários**: 50 ouro/dia cada
- **Melhorias**: Aumentar qualidade e lucros
- **Proteção**: Pagar guardas ou sofrer roubos
- **Reputação do negócio**: Afeta clientela
- **Eventos aleatórios**: Inspeções, festas, brigas

## ⚔️ Sistema de Combate Expandido

### Combate Corpo a Corpo
- **Combo system**: Sequências de ataques
- **Parry/Counter**: Timing preciso para contra-ataques
- **Stamina management**: Cada ação consome stamina
- **Weapon durability**: Armas degradam com uso

### Combate com Estados Alterados
- **Bêbado**: Movimentos imprevisíveis mas menos precisos
- **Drogado**: Força aumentada mas defesa reduzida
- **Ferido**: Limitações baseadas no ferimento
- **Amaldiçoado**: Efeitos variados por maldição

### PvP (Jogador vs Jogador)
- **Em Terra**: Duelos, emboscadas, batalhas em grupo
- **No Mar**: Batalhas navais, abordagens
- **Zonas Seguras**: Cidades principais sem PvP
- **Zonas de Guerra**: PvP livre com recompensas aumentadas
- **Sistema de Honra**: Afeta reputação baseado em ações PvP

---

*Este documento será expandido conforme o desenvolvimento avança*