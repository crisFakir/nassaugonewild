#!/bin/bash

# ============================================
# Script de Verificação do .gitignore
# Nassau Gone Wild - Unreal Engine Project
# ============================================

echo "🔍 Verificando .gitignore para Nassau Gone Wild..."
echo "=================================================="

# Cores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Verificar se estamos no diretório correto
if [ ! -f "NassauGoneWild.uproject" ] && [ ! -f "NassauGoneWild/NassauGoneWild.uproject" ]; then
    echo -e "${RED}❌ Erro: Não encontrado ficheiro .uproject${NC}"
    echo "Execute este script na pasta raiz do projeto."
    exit 1
fi

echo -e "${BLUE}📁 Verificando ficheiros essenciais...${NC}"

# Ficheiros que DEVEM estar no repositório
essential_files=(
    "NassauGoneWild/NassauGoneWild.uproject"
    "NassauGoneWild/Source/"
    "NassauGoneWild/Config/"
    "NassauGoneWild/Content/"
    ".gitattributes"
    "README.md"
)

for file in "${essential_files[@]}"; do
    if [ -e "$file" ]; then
        echo -e "${GREEN}✅ $file${NC}"
    else
        echo -e "${RED}❌ FALTA: $file${NC}"
    fi
done

echo ""
echo -e "${BLUE}🗑️  Verificando ficheiros que devem ser ignorados...${NC}"

# Ficheiros/pastas que devem ser ignorados
ignored_items=(
    "NassauGoneWild/Saved/Logs/"
    "NassauGoneWild/Saved/Crashes/"
    "NassauGoneWild/DerivedDataCache/"
    "NassauGoneWild/.vs/"
)

for item in "${ignored_items[@]}"; do
    if git check-ignore "$item" > /dev/null 2>&1; then
        echo -e "${GREEN}✅ $item (ignorado)${NC}"
    else
        if [ -e "$item" ]; then
            echo -e "${YELLOW}⚠️  $item (existe mas não ignorado)${NC}"
        else
            echo -e "${BLUE}ℹ️  $item (não existe)${NC}"
        fi
    fi
done

echo ""
echo -e "${BLUE}📊 Estatísticas do repositório:${NC}"
echo "Ficheiros rastreados: $(git ls-files | wc -l)"
echo "Ficheiros ignorados: $(git status --ignored --porcelain | grep '^!!' | wc -l)"

echo ""
echo -e "${BLUE}🔍 Ficheiros grandes no repositório:${NC}"
git ls-files | xargs ls -lh | awk '$5 ~ /^[0-9]+[MG]/ {print $5, $9}' | head -10

echo ""
echo -e "${GREEN}✅ Verificação completa!${NC}"
echo "Se encontrares problemas, revê o .gitignore ou contacta o desenvolvedor."