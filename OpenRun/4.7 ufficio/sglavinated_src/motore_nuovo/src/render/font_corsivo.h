// SPDX-License-Identifier: MIT
// GENERATO da motore_nuovo/strumenti_py/corsivo_a_header.py: non modificare a mano,
// si disegna in GRAFICA/ui/font/corsivo/corsivo.png. Ogni cifra e' un quadretto
// pieno e dice di quale lettera e' (1 = la prima); '.' = vuoto.
#pragma once
#include "core/types.h"

namespace sgl {
constexpr i32 CORSIVO_RIGHE = 5;
constexpr i32 CORSIVO_START_LETTERE = 5;
constexpr const char* CORSIVO_START[CORSIVO_RIGHE] = {
    "...1111.22222...33.....44..55555",
    "..1.......2....3..3...4..4...5..",
    ".11111...2.....3..3...4.4...5...",
    "....1....2....33333..4.4....5...",
    "1111....2....3....3.4...44.5....",
};
constexpr i32 CORSIVO_PAUSE_LETTERE = 5;
constexpr const char* CORSIVO_PAUSE[CORSIVO_RIGHE] = {
    "...11...22...3..3...4444..5555",
    "..1..1.2..2..3..3..4.....5....",
    ".1..1..2..2.3...3.44444..55...",
    ".111..2222..3..3.....4..5.....",
    "1....2...2.3333..4444..55555..",
};
constexpr i32 CORSIVO_WINNER_LETTERE = 6;
constexpr const char* CORSIVO_WINNER[CORSIVO_RIGHE] = {
    "..1..1..1..2..33...3..44...4...5555...66.",
    "..1..1..1..2..3.3..3..4.4..4..5......6..6",
    ".1..1..1..2..3..3.3..4..4.4...55.....6.6.",
    ".1..1..1..2..3...33..4...44..5......6.6..",
    "1111111..2..3....3..4....4..55555..6...66",
};
} // namespace sgl
