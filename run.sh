#!/bin/bash
set -e  # prekida skriptu ako neka komanda zakaže

# Opcionalno: očisti build ako je potrebno
if [ "$1" == "clean" ]; then
    echo "Čišćenje prethodnog build-a..."
    rm -rf build
fi

# Konfiguriši CMake (samo ako build folder ne postoji)
if [ ! -d build ]; then
    echo "Konfiguracija projekta..."
    cmake -S . -B build
fi

# Izgradi projekat
echo "Kompajliranje..."
cmake --build build

# Pokreni izvršni fajl
echo "Pokretanje..."
./build/hw4-Devilbull
