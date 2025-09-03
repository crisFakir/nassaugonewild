@echo off
REM Nassau Gone Wild - Setup Script para Windows
REM Este script configura o ambiente de desenvolvimento inicial

echo =========================================
echo    Nassau Gone Wild - Setup Inicial     
echo =========================================
echo.

REM Verificar se o Git LFS está instalado
where git-lfs >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ❌ Git LFS não está instalado!
    echo Por favor, instale o Git LFS primeiro:
    echo   https://git-lfs.github.com/
    pause
    exit /b 1
)

echo ✅ Git LFS detectado

REM Inicializar Git LFS
echo 📦 A Inicializar Git LFS...
git lfs install

REM Pull dos ficheiros LFS
echo 📥 A descarregar ficheiros grandes...
git lfs pull

REM Verificar se o Unreal Engine está instalado
where UnrealBuildTool >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo ✅ Unreal Build Tool detectado
    
    REM Gerar ficheiros do projeto
    echo 🔨 A gerar ficheiros do projeto...
    cd NassauGoneWild
    UnrealBuildTool -projectfiles -project="NassauGoneWild.uproject" -game -rocket -progress
    cd ..
) else (
    echo ⚠️  Unreal Build Tool não encontrado no PATH
    echo    Por favor, gira os ficheiros do projeto manualmente:
    echo    1. Navegue até NassauGoneWild\NassauGoneWild.uproject
    echo    2. Clique com botão direito - Generate Visual Studio project files
)

REM Criar diretórios importantes se não existirem
echo 📁 A criar estrutura de diretórios...

REM Diretórios para futuro conteúdo
mkdir NassauGoneWild\Content\Characters\Player 2>nul
mkdir NassauGoneWild\Content\Characters\NPCs 2>nul
mkdir NassauGoneWild\Content\Characters\Pets 2>nul
mkdir NassauGoneWild\Content\Weapons\Melee 2>nul
mkdir NassauGoneWild\Content\Weapons\Ranged 2>nul
mkdir NassauGoneWild\Content\Ships 2>nul
mkdir NassauGoneWild\Content\Environment\Islands 2>nul
mkdir NassauGoneWild\Content\Environment\Ocean 2>nul
mkdir NassauGoneWild\Content\UI\HUD 2>nul
mkdir NassauGoneWild\Content\UI\Menus 2>nul
mkdir NassauGoneWild\Content\Audio\Music 2>nul
mkdir NassauGoneWild\Content\Audio\SFX 2>nul
mkdir NassauGoneWild\Content\Audio\Ambient 2>nul

REM Diretórios para código fonte
mkdir NassauGoneWild\Source\NassauGoneWild\Characters 2>nul
mkdir NassauGoneWild\Source\NassauGoneWild\Combat 2>nul
mkdir NassauGoneWild\Source\NassauGoneWild\Naval 2>nul
mkdir NassauGoneWild\Source\NassauGoneWild\Crafting 2>nul
mkdir NassauGoneWild\Source\NassauGoneWild\Companions 2>nul
mkdir NassauGoneWild\Source\NassauGoneWild\UI 2>nul
mkdir NassauGoneWild\Source\NassauGoneWild\Systems 2>nul

echo ✅ Estrutura de diretórios criada

REM Mensagem final
echo.
echo =========================================
echo ✨ Setup concluído com sucesso!
echo =========================================
echo.
echo Próximos passos:
echo 1. Abra o projeto no Unreal Engine 5.6
echo 2. Compile o projeto (Ctrl+Shift+B no Visual Studio)
echo 3. Comece a desenvolver! 🏴‍☠️
echo.
echo Documentação:
echo - README.md: Visão geral do projeto
echo - DEVELOPMENT.md: Guia de desenvolvimento
echo.
echo Boa sorte na tua aventura pirata! ⚓
echo.
pause