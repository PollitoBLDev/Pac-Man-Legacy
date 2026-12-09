#!/bin/bash
# Script para compilar y generar ISO
set -e

echo "=== Compilando ELF ==="
make clean
make

echo "=== Generando ISO ==="
make iso

echo "=== Listo ==="
ls -lh pacman3d.iso
echo "Archivo: pacman3d.iso  (quemar con ImgBurn/AnyToISO)"