#!/bin/bash

# Nassau Gone Wild - Setup Script
# Este script configura o ambiente de desenvolvimento inicial

echo "========================================="
echo "   Nassau Gone Wild - Setup Inicial     "
echo "========================================="
echo ""

# Verificar se Git LFS está instalado
if ! command -v git-lfs &> /dev/null; then
    echo "❌ Git LFS não está instalado!"
    echo "Por favor, instale o Git LFS primeiro:"
    echo "  - Windows: https://git-lfs.github.com/"
    echo "  - Linux: sudo apt-get install git-lfs"
    echo "  - Mac: brew install git-lfs"
    exit 1
fi

echo "✅ Git LFS detectado"

# Inicializar Git LFS
echo "📦 Inicializando Git LFS..."
git lfs install

# Pull dos ficheiros LFS
echo "📥 Baixando ficheiros grandes..."
git lfs pull

# Verificar se Unreal Engine está no PATH (opcional)
if command -v UnrealBuildTool &> /dev/null; then
    echo "✅ Unreal Build Tool detectado"
    
    # Gerar ficheiros do projeto
    echo "🔨 Gerando ficheiros do projeto..."
    cd NassauGoneWild
    UnrealBuildTool -projectfiles -project="NassauGoneWild.uproject" -game -rocket -progress
    cd ..
else
    echo "⚠️  Unreal Build Tool não encontrado no PATH"
    echo "   Por favor, gere os ficheiros do projeto manualmente:"
    echo "   1. Navegue até NassauGoneWild/NassauGoneWild.uproject"
    echo "   2. Clique com botão direito → Generate Visual Studio project files"
fi

# Criar diretórios importantes se não existirem
echo "📁 Criando estrutura de diretórios..."

# Diretórios para futuro conteúdo
mkdir -p NassauGoneWild/Content/Characters/Player
mkdir -p NassauGoneWild/Content/Characters/NPCs
mkdir -p NassauGoneWild/Content/Characters/Pets
mkdir -p NassauGoneWild/Content/Weapons/Melee
mkdir -p NassauGoneWild/Content/Weapons/Ranged
mkdir -p NassauGoneWild/Content/Ships
mkdir -p NassauGoneWild/Content/Environment/Islands
mkdir -p NassauGoneWild/Content/Environment/Ocean
mkdir -p NassauGoneWild/Content/UI/HUD
mkdir -p NassauGoneWild/Content/UI/Menus
mkdir -p NassauGoneWild/Content/Audio/Music
mkdir -p NassauGoneWild/Content/Audio/SFX
mkdir -p NassauGoneWild/Content/Audio/Ambient

# Diretórios para código fonte
mkdir -p NassauGoneWild/Source/NassauGoneWild/Characters
mkdir -p NassauGoneWild/Source/NassauGoneWild/Combat
mkdir -p NassauGoneWild/Source/NassauGoneWild/Naval
mkdir -p NassauGoneWild/Source/NassauGoneWild/Crafting
mkdir -p NassauGoneWild/Source/NassauGoneWild/Companions
mkdir -p NassauGoneWild/Source/NassauGoneWild/UI
mkdir -p NassauGoneWild/Source/NassauGoneWild/Systems

echo "✅ Estrutura de diretórios criada"

# Mensagem final
echo ""
echo "========================================="
echo "✨ Setup concluído com sucesso!"
echo "========================================="
echo ""
echo "Próximos passos:"
echo "1. Abra o projeto no Unreal Engine 5.6"
echo "2. Compile o projeto (Ctrl+Shift+B no Visual Studio)"
echo "3. Comece a desenvolver! 🏴‍☠️"
echo ""
echo "Documentação:"
echo "- README.md: Visão geral do projeto"
echo "- DEVELOPMENT.md: Guia de desenvolvimento"
echo ""
echo "Boa sorte na sua aventura pirata! ⚓"