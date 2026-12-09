# 🎮 Pac-Man 3D - PlayStation 2 Homebrew

Juego de Pac-Man en 3D para PS2 con tres modos de juego.

## 🕹️ Modos

| Modo | Descripción |
|------|-------------|
| **Solitario** | Clásico Pac-Man contra 4 fantasmas con IA |
| **Cooperativo** | 2 jugadores como Pac-Man. Si ambos mueren = Game Over. ¡Acércense para revivirse! |
| **1 vs 1** | P1 es Pac-Man, P2 controla al fantasma principal |

## 🛠️ Requisitos

- [PS2SDK](https://github.com/ps2dev/ps2dev) instalado
- `gsKit` para gráficos 3D
- `mkisofs` (para generar ISO)
- Emulador: PCSX2 **o** PS2 real con FreeMcBoot + uLaunchELF

## 📦 Compilación

```bash
# Clonar
git clone https://github.com/TU_USUARIO/pacman3d-ps2.git
cd pacman3d-ps2

# Compilar ELF
make

# Generar ISO
./build_iso.sh