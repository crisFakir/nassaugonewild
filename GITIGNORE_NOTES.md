# Notas sobre .gitignore para Nassau Gone Wild

## Ficheiros Grandes Identificados

### SharedPCH.UnrealEd.Project.ValApi.ValExpApi.Cpp20.h.pch (3GB)
- **Localização**: Provavelmente em `Intermediate/Build/`
- **Tipo**: Precompiled Header Cache
- **Necessário?**: NÃO - É regenerado automaticamente
- **Deve estar no .gitignore?**: SIM

## Quando Adicionar .gitignore

Após confirmar que o projeto funciona noutro computador, adicionar ao .gitignore:

```gitignore
# Precompiled Headers - São regenerados automaticamente
*.pch
*.ipch

# Pastas que podem ser excluídas com segurança
Intermediate/Build/
Saved/Logs/
Saved/Crashes/
Saved/Autosaves/
Saved/SourceControl/
.vs/

# Ficheiros temporários do editor
*.tmp
*.temp
```

## Ficheiros que NUNCA devem estar no .gitignore

```
# MANTER SEMPRE no repositório:
*.uproject
Config/**
Content/**
Source/**
*.uasset (via Git LFS)
*.umap (via Git LFS)
```

## Teste de Clone

Antes de adicionar .gitignore, testar:
1. Clone em computador limpo
2. Abrir projeto no Unreal Engine
3. Verificar se compila corretamente
4. Testar funcionalidades básicas
5. Só depois adicionar .gitignore