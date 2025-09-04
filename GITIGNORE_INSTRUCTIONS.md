# 📋 Instruções do .gitignore - Nassau Gone Wild

## 🎯 Objetivo
Este `.gitignore` foi criado para ser **conservador** e **seguro**. Após testar com sucesso o clone do repositório noutro computador, este ficheiro exclui apenas elementos que são claramente desnecessários.

## ✅ O que é MANTIDO no repositório (ESSENCIAL):
- `Content/` - Todos os assets do jogo
- `Source/` - Código C++ do projeto  
- `Config/` - Configurações do projeto
- `Saved/Config/` - Configurações do editor (IMPORTANTE!)
- `Binaries/` - Executáveis compilados (podem ser necessários)
- `Intermediate/` - Alguns ficheiros podem ser necessários
- `*.uproject` - Ficheiro principal do projeto
- `*.uasset` e `*.umap` - Assets do Unreal

## 🗑️ O que é EXCLUÍDO (seguro de ignorar):
- `Saved/Logs/` - Logs do editor (regenerados)
- `Saved/Crashes/` - Relatórios de crash
- `DerivedDataCache/` - Cache (regenerado automaticamente)
- `.vs/` - Ficheiros temporários do Visual Studio
- `*.pch` - Precompiled headers (incluindo o de 3GB)
- `cv2.pyd` - Ficheiro Python de 67MB
- `UE5.vcxproj*` - Ficheiros de projeto VS grandes

## 🧪 Como testar se está a funcionar:
```bash
# Executar o script de teste
./test_gitignore.sh

# Verificar ficheiros ignorados
git status --ignored --porcelain

# Verificar tamanho do repositório
git count-objects -vH
```

## ⚠️ IMPORTANTE - Warnings de Segurança
Se encontraste warnings de segurança ao clonar, podem estar relacionados com:

1. **Git LFS**: Certifica-te que tens instalado
   ```bash
   git lfs install
   git lfs pull
   ```

2. **Ficheiros executáveis**: Alguns ficheiros em `Binaries/` podem gerar warnings
   - São necessários para o funcionamento
   - Podes verificar com antivírus se necessário

3. **Ficheiros Python**: O `cv2.pyd` agora é ignorado, mas se já estava no repo:
   ```bash
   git rm --cached NassauGoneWild/Intermediate/PipInstall/Lib/site-packages/cv2/cv2.pyd
   ```

## 🔄 Se precisares de ajustar:

### Adicionar mais exclusões:
Edita o `.gitignore` e adiciona o padrão desejado.

### Remover ficheiro já rastreado:
```bash
git rm --cached caminho/para/ficheiro
git commit -m "Remove ficheiro desnecessário do tracking"
```

### Verificar se um ficheiro será ignorado:
```bash
git check-ignore caminho/para/ficheiro
```

## 📊 Estatísticas Atuais:
Após aplicar este `.gitignore`:
- Ficheiros grandes excluídos: ~70MB+ (cv2.pyd, .pch, etc.)
- Pastas temporárias ignoradas: Logs, Crashes, DerivedDataCache
- Funcionalidade mantida: 100% (testado com clone bem-sucedido)

## 🚨 Se tiveres problemas:
1. Verifica se tens Git LFS instalado e configurado
2. Executa `git lfs pull` após clonar
3. Verifica se o Unreal Engine consegue abrir o projeto
4. Se algo não funcionar, contacta o desenvolvedor

---
**Criado após teste bem-sucedido de clone noutro computador** ✅