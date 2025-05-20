#!/bin/bash

# Konfiguriši (samo ako je potrebno)
cmake -S . -B build

# Izgradi projekat (kompajlira samo šta treba)
cmake --build build

# Pokreni izvršni fajl
./build/hw4-Devilbull
