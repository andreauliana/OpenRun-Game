#!/bin/sh
# SPDX-License-Identifier: MIT
# Wrapper V48-W2: esegue misura_pi dalla radice sglavinated_src.
# Uso: sh UFFICIO/Officina/TOOL/misura_pi.sh [cartella_out] [secondi] [livello]
exec ./UFFICIO/Officina/build/misura_pi "$@"
