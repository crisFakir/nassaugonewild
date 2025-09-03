# Guia de Desenvolvimento - Nassau Gone Wild

## 📋 Convenções de Código

### C++ 
- **Naming Convention**: PascalCase para classes, camelCase para variáveis e funções
- **Prefixos de Classes Unreal**:
  - `A` - Actor
  - `U` - UObject
  - `F` - Struct
  - `E` - Enum
  - `I` - Interface

### Blueprints
- **Prefixos**:
  - `BP_` - Blueprint Classes
  - `WBP_` - Widget Blueprints
  - `ABP_` - Animation Blueprints
  - `AI_` - AI Controllers
  - `BT_` - Behavior Trees

## 🏗️ Arquitetura do Projeto

### Módulos Principais

#### 1. Sistema de Personagem
- **Localização**: `Source/NassauGoneWild/Characters/`
- **Responsabilidades**:
  - Movimento e física do personagem
  - Sistema de atributos (saúde, stamina, fome, sede)
  - Inventário pessoal

#### 2. Sistema de Combate
- **Localização**: `Source/NassauGoneWild/Combat/`
- **Componentes**:
  - Combate corpo a corpo
  - Combate à distância
  - Sistema de dano e defesa

#### 3. Sistema Naval
- **Localização**: `Source/NassauGoneWild/Naval/`
- **Features**:
  - Controlo de navios
  - Física da água
  - Combate naval
  - Sistema de tripulação

#### 4. Sistema de Craft
- **Localização**: `Source/NassauGoneWild/Crafting/`
- **Elementos**:
  - Receitas de craft
  - Sistema de recursos
  - Melhorias de equipamento

#### 5. Sistema de Pets/Companheiros
- **Localização**: `Source/NassauGoneWild/Companions/`
- **Funcionalidades**:
  - IA de companheiros
  - Sistema de comandos
  - Progressão e habilidades

## 🎮 Sistemas de Gameplay

### Sistema de Progressão
```cpp
// Exemplo de estrutura de skill tree
USTRUCT(BlueprintType)
struct FSkillNode
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString SkillName;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 RequiredLevel;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FString> Prerequisites;
};
```

### Sistema de Metabolismo
- **Fome**: Diminui ao longo do tempo, afeta stamina
- **Sede**: Diminui mais rápido que fome, afeta velocidade
- **Saúde**: Regenera com comida e poções (regeneração mais rápida com stamina alta)
- **Stamina**: Usada para correr, nadar e combate
  - Regenerável através de items consumíveis
  - Quanto mais stamina, mais rápida a regeneração de saúde
- **Estados Alterados**:
  - Embriaguez: Afeta movimento, visão e combate
  - Intoxicação: Efeitos visuais e de performance
  - Doenças: Podem ser contraídas em bordéis ou combate

### Sistema de Economia
- **Moedas**: Ouro, Prata, Bronze, Diamantes e Joias preciosas
- **Estabelecimentos Comerciais**:
  - **Lojas de Armas**: Venda e compra de armamento
  - **Lojas de Ingredientes/Comida**: Suprimentos alimentares
  - **Lojas de Animais**: Pets e montarias
  - **Lojas de Poções**: Elixires e remédios
  - **Lojas de Roupas**: Vestuário e acessórios
  - **Penhor**: Compra e venda de items valiosos
  - **Pubs/Saloons**: Comida e bebida com interações sociais
  - **Bordéis**: Serviços especiais e recuperação de stats
  - **Curandeiros/Médicos**: Tratamento de ferimentos e doenças
  - **Hotéis**: Aluguer de quartos para descanso
- **Sistema de Negócios**: Possibilidade de ser proprietário
- **Mercado Negro**: Venda de items ilegais e drogas
- **Sistema de troca** entre jogadores

### Sistema de Interação Social
- **Gauge de Relacionamento**:
  - Arqui-inimigo (mais negativo)
  - Inimigo (muito negativo)
  - Incompatível (negativo)
  - Desconfiança (ligeiramente negativo)
  - Indiferente/Desconhecido (neutro)
  - Empatia (ligeiramente positivo)
  - Colega (positivo)
  - Amigo (muito positivo)
  - Confiança (máximo positivo)
  - Amor (nível especial para relações amorosas)
- **Interações Disponíveis**:
  - Conversar, cumprimentar, apertar mão
  - Abraçar, beijar (requer nível de confiança)
  - Lutar, discutir
  - Fazer amor (requer nível amor ou pagamento em bordéis)
  - Partilhar refeições
  - Tocar música e fazer festas

### Sistema de Trabalho
- **Empregos Disponíveis**:
  - **Pubs/Saloons**: Servir, cozinhar com mini-games interativos
    - Grelhar bifes (timing e sequência de botões)
    - Preparar bebidas
    - Servir clientes
  - **Autoridades**: Perseguir criminosos, multar, prender
  - **Médicos**: Tratar pacientes
  - **Outros estabelecimentos**: Gameplay variado
- **Sistema de Craft Interativo**:
  - Mini-games para cada tipo de craft
  - Multi-tasking durante preparação
  - Qualidade baseada em performance

### Sistema de Habitação
- **Tipos de Propriedades**:
  - Quartos de hotel (aluguer temporário)
  - Casas (aluguer ou compra)
  - Bases construídas pelo jogador
- **Funcionalidades**:
  - Armazenamento em baús
  - Cozinha e craft stations
  - Sistema de chaves partilhadas
  - Trancar/destrancar portas
  - Decoração e personalização
  - Cultivo de plantas/drogas

### Sistema de Tripulação
- **Contratação**: Baseada em reputação
- **Gestão**:
  - Atribuir funções no navio
  - Trabalhar em negócios do jogador
  - Partilha de capitania
  - Sistema de moral e lealdade
- **Atributos Especiais**: Tripulantes únicos com habilidades

### Sistema Sobrenatural Expandido
- **Amuletos**: Proteção ou maldições
- **Tesouros Amaldiçoados**:
  - Morte de tripulação
  - Conflitos por ganância
  - Perseguição por espíritos
  - Maldições de sangue
- **Tesouros Abençoados**:
  - Sorte aumentada
  - Saúde melhorada
  - Invencibilidade temporária
  - Armas mais poderosas
  - Novos poderes mágicos
  - Bónus monetários
  - Tripulantes especiais

### Sistema Legal e Criminal
- **Autoridades**:
  - Guardas e soldados
  - Sistema de procurado (wanted)
  - Multas e prisão
- **Atividades Ilegais**:
  - Cultivo e venda de drogas
  - Contrabando
  - Pirataria
  - Roubo e assalto

### Sistema de Inimigos
- **Piratas Rivais**: Competição por loot
- **Marinha**: Forças da lei no mar
- **Criaturas Sobrenaturais**: Fantasmas, maldições
- **Bandidos**: Criminosos terrestres

## 🔧 Configurações de Performance

### Otimizações Recomendadas
1. **LOD (Level of Detail)**: Configurar para todos os modelos 3D
2. **Occlusion Culling**: Ativo por padrão
3. **Distance Culling**: Ajustar para elementos decorativos
4. **Texture Streaming**: Configurado no DefaultEngine.ini

### Configurações de Qualidade
```ini
[/Script/Engine.RendererSettings]
r.DefaultFeature.AntiAliasing=2
r.TemporalAA.Upsampling=True
r.DefaultFeature.MotionBlur=False
r.SceneColorFringeQuality=0
```

## 🐛 Debug e Testing

### Comandos de Console Úteis
- `stat fps` - Mostrar FPS
- `stat unit` - Mostrar tempos de frame
- `showdebug navigation` - Debug de navegação AI
- `debugcamera` - Câmera livre para debug

### Ferramentas de Profile
1. **Unreal Insights** - Para profiling detalhado
2. **Stat Commands** - Para métricas em tempo real
3. **Console Variables** - Para ajustes rápidos

## 📦 Sistema de Build

### Configurações de Build
- **Development**: Para desenvolvimento e teste
- **DebugGame**: Para debugging detalhado
- **Shipping**: Build final otimizada

### Processo de Build
```bash
# Build do editor
UnrealBuildTool.exe NassauGoneWildEditor Win64 Development

# Build do jogo
UnrealBuildTool.exe NassauGoneWild Win64 Shipping
```

## 🎨 Diretrizes de Arte

### Paleta de Cores
- **Tema Principal**: Tons de azul (mar) e dourado (tesouro)
- **Ambientes**: Cores quentes para ilhas tropicais
- **UI**: Estilo pergaminho antigo com detalhes dourados

### Estilo Visual
- **Realismo estilizado** - Não hiper-realista mas detalhado
- **Inspiração**: Assassin's Creed IV + Sea of Thieves
- **Atmosfera**: Caribenha do século XVIII com elementos fantásticos

## 🔊 Áudio

### Categorias de Som
1. **Ambiente**: Sons do mar, vento, fauna
2. **Combate**: Espadas, tiros, explosões
3. **UI**: Feedback sonoro para ações
4. **Música**: Trilha orquestral épica com temas piratas

## 🌐 Preparação para Multiplayer

### Considerações de Rede
- **Replicação**: Marcar propriedades importantes como `Replicated`
- **RPCs**: Usar para ações críticas
- **Prediction**: Implementar para movimento suave

### Arquitetura Multiplayer (Futuro)
```cpp
// Exemplo de propriedade replicada
UPROPERTY(Replicated)
float Health;

// Função RPC
UFUNCTION(Server, Reliable)
void ServerFireWeapon();
```

## 📝 Checklist de Desenvolvimento

### Fase Atual - Fundação
- [ ] Configurar sistema de input expandido
- [ ] Criar character controller base
- [ ] Implementar câmera dinâmica
- [ ] Sistema básico de movimento (andar, correr, pular)
- [ ] Protótipo de combate melee
- [ ] UI básica (HUD com saúde/stamina)

### Próximos Passos
- [ ] Sistema de inventário
- [ ] Mecânicas de natação
- [ ] Interação com objetos
- [ ] Sistema de diálogos
- [ ] Save/Load system

## 🔗 Recursos Úteis

### Documentação
- [Unreal Engine 5 Documentation](https://docs.unrealengine.com/5.0/)
- [C++ Coding Standards](https://docs.unrealengine.com/5.0/en-US/epic-cplusplus-coding-standard-for-unreal-engine/)
- [Best Practices](https://docs.unrealengine.com/5.0/en-US/recommended-asset-naming-conventions-in-unreal-engine-projects/)

### Plugins Recomendados
- **Water System**: Para física realista da água
- **Dialogue System**: Para sistema de diálogos complexo
- **Advanced Locomotion System**: Para movimento fluido

## 💡 Notas de Design

### Princípios Core
1. **Imersão**: Cada sistema deve contribuir para a fantasia pirata
2. **Progressão Significativa**: Cada upgrade deve ser perceptível
3. **Exploração Recompensadora**: Segredos e tesouros em todo lugar
4. **Narrativa Emergente**: Sistemas que criam histórias únicas

### Elementos Únicos
- **Maldições Dinâmicas**: Afetam gameplay temporariamente
- **Lendas e Mitos**: Bosses e locais especiais
- **Clima Dinâmico**: Afeta navegação e combate
- **Reputação**: Sistema que afeta interações com NPCs

---

*Última atualização: Janeiro 2025*