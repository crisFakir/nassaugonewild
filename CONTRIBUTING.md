# Guia de Contribuição - Nassau Gone Wild

## 🤝 Bem-vindo!

Obrigado pelo interesse em contribuir para o Nassau Gone Wild! Este documento fornece diretrizes para contribuições futuras ao projeto.

## 📋 Antes de Contribuir

### 1. Configuração do Ambiente

Certifique-se de ter:
- Unreal Engine 5.6 instalado
- Visual Studio 2022 ou superior
- Git com Git LFS configurado
- Executado o script de setup (`setup.sh` ou `setup.bat`)

### 2. Familiarize-se com o Projeto

- Leia o [README.md](README.md) para entender a visão do projeto
- Consulte o [DEVELOPMENT.md](DEVELOPMENT.md) para detalhes técnicos
- Explore a estrutura de código existente

## 🔄 Processo de Contribuição

### 1. Criar uma Issue

Antes de começar a trabalhar:
- Verifique se já existe uma issue relacionada
- Crie uma nova issue descrevendo:
  - O problema ou feature
  - Sua proposta de solução
  - Impacto esperado

### 2. Fork e Branch

```bash
# Fork o repositório no GitHub
# Clone seu fork
git clone https://github.com/seu-usuario/nassaugonewild.git

# Crie uma branch para sua feature
git checkout -b feature/nome-da-feature

# Ou para correções
git checkout -b fix/nome-do-fix
```

### 3. Desenvolvimento

#### Padrões de Código

**C++:**
```cpp
// Bom ✅
class ANGWCharacter : public ACharacter
{
    GENERATED_BODY()
    
public:
    ANGWCharacter();
    
    UFUNCTION(BlueprintCallable, Category = "Combat")
    void AttackMelee();
    
private:
    UPROPERTY(EditDefaultsOnly, Category = "Stats")
    float MaxHealth = 100.0f;
};

// Evitar ❌
class character {
    public:
    float health;
    void attack() {}
};
```

**Blueprints:**
- Use comentários para explicar lógica complexa
- Organize nodes em grupos lógicos
- Evite "spaghetti" - mantenha fluxos limpos

#### Commits

Use mensagens descritivas:
```bash
# Bom ✅
git commit -m "feat: Adiciona sistema de combate corpo a corpo"
git commit -m "fix: Corrige bug de colisão no navio"
git commit -m "docs: Atualiza documentação do sistema de craft"

# Evitar ❌
git commit -m "fix"
git commit -m "updates"
```

**Prefixos de Commit:**
- `feat:` Nova funcionalidade
- `fix:` Correção de bug
- `docs:` Documentação
- `style:` Formatação (sem mudança de lógica)
- `refactor:` Refatoração de código
- `perf:` Melhorias de performance
- `test:` Adição de testes
- `chore:` Tarefas de manutenção

### 4. Testes

Antes de submeter:
- [ ] Compile o projeto sem erros
- [ ] Teste a funcionalidade no editor
- [ ] Verifique performance (FPS estável)
- [ ] Teste em diferentes resoluções
- [ ] Valide que não quebrou features existentes

### 5. Pull Request

#### Checklist do PR

- [ ] Código segue os padrões do projeto
- [ ] Documentação atualizada (se necessário)
- [ ] Screenshots/vídeos para mudanças visuais
- [ ] Descrição clara do que foi alterado
- [ ] Referência à issue relacionada

#### Template de PR

```markdown
## Descrição
Breve descrição das mudanças

## Tipo de Mudança
- [ ] Bug fix
- [ ] Nova feature
- [ ] Breaking change
- [ ] Documentação

## Como Testar
1. Passos para reproduzir/testar
2. Comportamento esperado

## Screenshots
(se aplicável)

## Checklist
- [ ] Código compila sem warnings
- [ ] Testado no editor
- [ ] Documentação atualizada
- [ ] Sem quebra de funcionalidades existentes

Fixes #(issue number)
```

## 🎨 Contribuições de Arte/Assets

### Requisitos
- **Modelos 3D**: FBX format, escala correta para Unreal
- **Texturas**: PBR workflow, resolução power of 2
- **Áudio**: WAV format, 44.1kHz ou 48kHz

### Naming Convention
```
T_AssetName_D    (Diffuse/Albedo)
T_AssetName_N    (Normal)
T_AssetName_M    (Metallic)
T_AssetName_R    (Roughness)
T_AssetName_AO   (Ambient Occlusion)

SM_AssetName     (Static Mesh)
SK_AssetName     (Skeletal Mesh)
A_AssetName      (Animation)
```

## 🐛 Reportar Bugs

Use o template de issue para bugs:

```markdown
**Descrição do Bug**
Descrição clara e concisa

**Passos para Reproduzir**
1. Vá para '...'
2. Clique em '...'
3. Veja o erro

**Comportamento Esperado**
O que deveria acontecer

**Screenshots/Vídeos**
Se aplicável

**Ambiente:**
- OS: [ex: Windows 11]
- GPU: [ex: RTX 3080]
- RAM: [ex: 16GB]
- Versão do Unreal: [ex: 5.6]
```

## 💡 Sugerir Features

Use o template de issue para features:

```markdown
**Problema**
Que problema esta feature resolve?

**Solução Proposta**
Como você imagina a implementação?

**Alternativas**
Outras formas de resolver?

**Contexto Adicional**
Referências, exemplos, etc.
```

## 📚 Recursos para Contribuidores

### Documentação Útil
- [Unreal Engine C++ Programming](https://docs.unrealengine.com/5.0/en-US/programming-with-cplusplus-in-unreal-engine/)
- [Blueprint Best Practices](https://docs.unrealengine.com/5.0/en-US/blueprint-best-practices/)
- [Performance Guidelines](https://docs.unrealengine.com/5.0/en-US/performance-guidelines-for-mobile-devices/)

### Ferramentas Recomendadas
- **Visual Studio 2022**: IDE principal
- **Rider for Unreal**: Alternativa ao VS
- **Git Kraken/SourceTree**: GUI para Git
- **Beyond Compare**: Ferramenta de diff/merge

## 🏴‍☠️ Código de Conduta

### Nossos Valores
- **Respeito**: Trate todos com respeito
- **Colaboração**: Trabalhe em equipa
- **Qualidade**: Busque excelência
- **Criatividade**: Incentive inovação
- **Diversão**: Lembre-se, estamos fazendo um jogo!

### Comportamento Inaceitável
- Assédio ou discriminação
- Trolling ou insultos
- Publicação de informação privada
- Conduta não profissional

## 📧 Contacto

Para questões sobre contribuições:
- Abra uma issue com tag `[QUESTION]`
- Discussões no GitHub Discussions (quando disponível)

## 🙏 Agradecimentos

Todos os contribuidores serão creditados no jogo!

---

*"Juntos, navegaremos para criar o melhor jogo pirata de sempre!"* 🏴‍☠️⚓