#!/bin/bash

echo "🧪 Testando .gitignore..."
echo "=========================="

# Testar ficheiros específicos
test_files=(
    "NassauGoneWild/Saved/Logs/test.log"
    "NassauGoneWild/DerivedDataCache/test.cache"
    "NassauGoneWild/.vs/test.vs"
    "NassauGoneWild/Intermediate/cv2.pyd"
    "NassauGoneWild/Intermediate/UE5.vcxproj"
)

for file in "${test_files[@]}"; do
    if git check-ignore "$file" > /dev/null 2>&1; then
        echo "✅ IGNORADO: $file"
    else
        echo "❌ NÃO IGNORADO: $file"
    fi
done

echo ""
echo "📁 Verificando pastas que devem ser ignoradas..."
test_dirs=(
    "NassauGoneWild/Saved/Logs"
    "NassauGoneWild/DerivedDataCache"
    "NassauGoneWild/.vs"
)

for dir in "${test_dirs[@]}"; do
    if git check-ignore "$dir" > /dev/null 2>&1; then
        echo "✅ PASTA IGNORADA: $dir"
    else
        echo "❌ PASTA NÃO IGNORADA: $dir"
    fi
done