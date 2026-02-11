#!/bin/bash

# Este script irá guiá-lo através do processo de flashing da imagem do Recalbox
# e restauração dos seus arquivos de backup.
#
# AVISO CRÍTICO: O comando 'dd' é EXTREMAMENTE DESTRUTIVO.
# Certifique-se de selecionar o DISPOSITIVO CORRETO para o seu cartão SD.
# Flashear o dispositivo errado APAGARÁ PERMANENTEMENTE os dados de QUALQUER disco!
#
# Pré-requisitos:
# 1. O arquivo de imagem do Recalbox (.img) deve estar disponível.
# 2. O cartão SD deve estar inserido no seu computador.
# 3. Este script assume que você já fez backup de seus dados na pasta
#    /home/lemoreira/git/recalbox/memory_card_backup/SHARE/
# 4. O arquivo de configuração otimizado está em
#    /home/lemoreira/git/recalbox/optimized_recalbox.conf
# 5. O ambiente permite o uso de 'sudo' sem senha.

echo "--- Processo de Instalação do Recalbox no Cartão SD e Restauração de Dados ---"

# --- Parte 1: Flashing da Imagem do Recalbox ---

echo ""
echo "## Parte 1: Flashing da Imagem do Recalbox ##"
echo ""

# 1.1 Obter o caminho para o arquivo de imagem do Recalbox
DEFAULT_IMG_PATH=$(find ./output/images/recalbox/ -name "*.img" 2>/dev/null | head -n 1)
read -p "Por favor, insira o caminho COMPLETO para o arquivo de imagem do Recalbox (.img) [$DEFAULT_IMG_PATH]: " RECALBOX_IMG_PATH
RECALBOX_IMG_PATH=${RECALBOX_IMG_PATH:-$DEFAULT_IMG_PATH}

if [ ! -f "$RECALBOX_IMG_PATH" ]; then
    echo "Erro: O arquivo de imagem '$RECALBOX_IMG_PATH' não foi encontrado."
    exit 1
fi

# 1.2 Identificar o dispositivo do cartão SD
echo ""
echo "Dispositivos de disco disponíveis (use 'lsblk' para verificar com cuidado):"
lsblk -o NAME,SIZE,TYPE,MOUNTPOINTS,MODEL
echo ""
read -p "AVISO CRÍTICO: Insira o CAMINHO DO DISPOSITIVO para o seu cartão SD (ex: /dev/sdb, /dev/mmcblk0): " SD_DEVICE_PATH

# Validação básica do caminho do dispositivo
if [[ ! "$SD_DEVICE_PATH" =~ ^/dev/(sd[a-z]|mmcblk[0-9])$ ]]; then
    echo "Erro: Caminho do dispositivo SD inválido. Deve ser algo como /dev/sdb ou /dev/mmcblk0."
    exit 1
fi

echo ""
echo "================================================================================="
echo "AVISO DESTRUTIVO: VOCÊ ESTÁ PRESTES A APAGAR COMPLETAMENTE O DISPOSITIVO:"
echo "                               $SD_DEVICE_PATH"
echo "TODOS OS DADOS NESTE DISPOSITIVO SERÃO PERDIDOS PERMANENTEMENTE!"
echo "================================================================================="
echo ""
echo "Para prosseguir com o flashing, COPIE E COLE o seguinte comando em seu terminal E PRESSIONE ENTER para executá-lo:"
echo ""
echo "sudo dd if="$RECALBOX_IMG_PATH" of="$SD_DEVICE_PATH" bs=4M status=progress conv=fsync"
echo ""
read -p "Pressione ENTER APENAS depois de ter EXECUTADO o comando 'dd' no seu terminal e o processo estiver concluído."

echo ""
echo "Flasheamento da imagem concluído. Agora, remova o cartão SD do computador e insira-o no seu Raspberry Pi 5."
echo "Permita que o Recalbox inicialize completamente e realize a configuração inicial (idioma, rede, controle)."
echo "Após a primeira inicialização, desligue o RPi5 e recoloque o cartão SD no seu computador."
echo "O sistema de arquivos 'SHARE' do Recalbox deverá estar montado agora."
echo ""
read -p "Pressione ENTER quando o cartão SD estiver novamente no seu computador e a partição 'SHARE' estiver montada."

# --- Parte 2: Restauração de Configurações e Conteúdo ---

echo ""
echo "## Parte 2: Restauração de Configurações e Conteúdo ##"
echo ""

BACKUP_DIR="/home/lemoreira/git/recalbox/memory_card_backup/SHARE"
OPTIMIZED_CONFIG="/home/lemoreira/git/recalbox/optimized_recalbox.conf"

echo "Partições montadas atualmente:"
lsblk -o NAME,SIZE,TYPE,MOUNTPOINTS,MODEL
echo ""
read -p "Por favor, insira o PONTO DE MONTAGEM da partição 'SHARE' do seu cartão SD (ex: /run/media/lemoreira/SHARE): " SHARE_MOUNT_POINT

# Validação do ponto de montagem
if [ ! -d "$SHARE_MOUNT_POINT" ] || [ ! -w "$SHARE_MOUNT_POINT" ]; then
    echo "Erro: O ponto de montagem '$SHARE_MOUNT_POINT' não é um diretório válido ou não tem permissões de escrita."
    exit 1
fi

echo "Copiando ROMs, Saves e BIOS do backup para '$SHARE_MOUNT_POINT'..."
sudo cp -r "$BACKUP_DIR/roms/"* "$SHARE_MOUNT_POINT/roms/"
sudo cp -r "$BACKUP_DIR/saves/"* "$SHARE_MOUNT_POINT/saves/"
sudo cp -r "$BACKUP_DIR/bios/"* "$SHARE_MOUNT_POINT/bios/"
echo "ROMs, Saves e BIOS copiados."

# Copiar gamelists se existirem
if [ -d "$BACKUP_DIR/gamelists" ]; then
    echo "Copiando gamelists..."
    sudo cp -r "$BACKUP_DIR/gamelists/"* "$SHARE_MOUNT_POINT/gamelists/"
    echo "Gamelists copiadas."
fi

# Copiar os scrappings (imagens e vídeos)
echo "Copiando mídia scrappeada (imagens e vídeos)..."
# Isto irá copiar todos os diretórios de mídia dentro de cada romset
# O find deve ser usado com cuidado para garantir que a pasta 'media' de cada sistema seja copiada para o local correto.
# Exemplo de cópia para cada diretório de sistema dentro de roms
for system_dir in "$BACKUP_DIR"/roms/*/; do
    system_name=$(basename "$system_dir")
    if [ -d "$system_dir/media" ]; then
        echo "Copiando mídia para sistema: $system_name"
        sudo cp -r "$system_dir/media/" "$SHARE_MOUNT_POINT/roms/$system_name/"
    fi
done
echo "Mídia scrappeada copiada (se existia)."

echo "Substituindo recalbox.conf otimizado..."
# Certifique-se de que o diretório 'system' existe na partição SHARE
sudo mkdir -p "$SHARE_MOUNT_POINT/system"
sudo cp "$OPTIMIZED_CONFIG" "$SHARE_MOUNT_POINT/system/recalbox.conf"
echo "recalbox.conf otimizado aplicado."

echo ""
echo "--- Restauração Concluída! ---"
echo ""
echo "Agora você pode ejetar com segurança o cartão SD do seu computador."
echo "Insira-o no seu Raspberry Pi 5 e inicie o Recalbox."
echo "Ele deve inicializar com suas configurações otimizadas, o tema 'Next Pixel' e todos os seus jogos."
echo ""
echo "Lembre-se de que para as configurações internas de resolução e filtragem de textura do PSX,"
echo "você precisará ajustá-las manualmente no menu OSD do RetroArch (Hotkey + B no jogo)."
echo ""