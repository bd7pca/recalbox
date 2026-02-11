#!/bin/bash
set -x # Keep set -x for now, will remove after confirming local build works

# Script para construir a imagem do Recalbox a partir do código-fonte,
# emulando o processo de CI/CD do GitLab.
#
# Pré-requisitos:
# 1. Docker deve estar instalado e em execução.
# 2. Seu usuário deve pertencer ao grupo 'docker' (sudo usermod -a -G docker $USER).
#    Se você adicionou seu usuário ao grupo docker, faça logoff e login novamente.
# 3. Este script deve ser executado a partir do diretório raiz do projeto recalbox.

echo "--- Iniciando o processo de construção do Recalbox ---"

# Defina a arquitetura alvo.
# Para Raspberry Pi 5 (64-bit), usamos 'rpi5_64'.
export ARCH="rpi5_64"
export RECALBOX_VERSION="development" # Definindo a versão explicitamente
# Mock CI_PIPELINE_ID for local build consistency with GitLab CI
export CI_PIPELINE_ID="local-build-$(date +%Y%m%d%H%M%S)"

echo "Arquitetura alvo definida para: $ARCH"
echo "Versão do Recalbox definida para: $RECALBOX_VERSION"
echo "ID do Pipeline (simulado): $CI_PIELINE_ID"
echo "Iniciando a construção emulando o processo de CI/CD..."
echo "Isso pode levar VÁRIAS HORAS, dependendo da sua conexão com a internet e do poder de processamento do seu computador."
echo "Por favor, seja paciente."

# --- Emulando o pipeline de Build do GitLab CI/CD ---

# Definir variáveis de ambiente e diretórios
WORKDIR="$(pwd)"
CCACHE="true" # Habilitar CCACHE para otimização, se configurado no Dockerfile
OUTPUTDIR="${WORKDIR}/output"
DL_DIR="${WORKDIR}/dl"
CCACHE_DIR="/var/tmp/recalbox-ccache" # Usar um diretório temporário no host para ccache

mkdir -p "${OUTPUTDIR}" "${DL_DIR}" "${CCACHE_DIR}"

# 1. Construir a imagem Docker de desenvolvimento
docker build -t "recalbox-${ARCH}" .

# 2. Executar comandos de inicialização e build dentro do container Docker
docker run --rm --tmpfs /tmp:exec --security-opt seccomp=unconfined \
    -w /work \
    -v "${WORKDIR}:/work" \
    -v "${OUTPUTDIR}:/work/output" \
    -v "${DL_DIR}:/share/dl" \
    -v "${CCACHE_DIR}:/share/ccache" \
    -e "ARCH=${ARCH}" \
    -e "PACKAGE=${PACKAGE}" \
    -e "RECALBOX_VERSION=${RECALBOX_VERSION}" \
    -e "RECALBOX_CCACHE_ENABLED=${CCACHE}" \
    -e "FORCE_UNSAFE_CONFIGURE=1" \
    "recalbox-${ARCH}" \
    /bin/bash -c " \
        set -x; \
        echo '>>> Reseting buildroot submodule'; \
        ( cd buildroot && git reset HEAD --hard && git clean -dfx ); \
        echo '>>> Fetching buildroot submodule'; \
        ( git submodule update --init buildroot ); \
        echo '>>> Making recalbox-${ARCH}_defconfig'; \
        make -f /work/Makefile BR2_DL_DIR=/share/dl recalbox-${ARCH}_defconfig; \
        echo '>>> Running main make command'; \
        make -f /work/Makefile BR2_DL_DIR=/share/dl; \
        echo '>>> Listing contents of /work/output/images/recalbox/ inside container:'; \
        ls -F /work/output/images/recalbox/; \
    "

# Verifique o código de saída do comando anterior
if [ $? -eq 0 ]; then
    echo "--- Construção do Recalbox CONCLUÍDA com sucesso! ---"
    echo "A imagem final (.img) deve estar localizada em: ${OUTPUTDIR}/images/recalbox/"
    echo "Você pode encontrar a imagem com um nome como 'recalbox-${ARCH}.img'."
else
    echo "--- Erro durante a construção do Recalbox. Por favor, verifique a saída acima para detalhes. ---"
    exit 1
fi

echo "Próximo passo: Use o script install.sh para flashear a imagem no seu cartão SD e restaurar os dados."
