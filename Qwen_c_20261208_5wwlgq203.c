#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <stdio.h>
#include <tamtypes.h>
#include <libpad.h>
#include "game.h"

// Estados del juego
typedef enum {
    STATE_MENU,
    STATE_SOLO,
    STATE_COOP,
    STATE_VS,
    STATE_GAMEOVER
} GameState;

// Modos de control
typedef enum {
    MODE_NONE,
    MODE_SOLO,
    MODE_COOP,    // Ambos son Pac-Man
    MODE_VS       // P1=Pac-Man, P2=Fantasma
} GameMode;

static GameState currentState = STATE_MENU;
static GameMode currentMode = MODE_NONE;
static int menuSelection = 0;
static char menuOptions[3][32] = {
    "MODO SOLITARIO",
    "MODO COOPERATIVO",
    "MODO 1 VS 1 (FANTASMA)"
};

// Buffers para los dos pads
static char padBuf[2][256] __attribute__((aligned(64)));
static int padInitialized[2] = {0, 0};
static struct padButtonStatus buttons[2];

// Inicialización de pads
void initPads() {
    int ret;
    padInit(0);
    
    for (int port = 0; port < 2; port++) {
        ret = padPortOpen(port, 0, padBuf[port]);
        if (ret == 1) {
            padInitialized[port] = 1;
        }
    }
}

// Lee estado del pad
int readPad(int port) {
    if (!padInitialized[port]) return 0;
    int state = padGetState(port, 0);
    if (state == PAD_STABLE || state == PAD_FINDCTP1) {
        padRead(port, 0, &buttons[port]);
        return ~buttons[port].btns; // botones presionados
    }
    return 0;
}

// Menú principal
void updateMenu() {
    int p1 = readPad(0);
    
    if (p1 & PAD_UP)   menuSelection = (menuSelection + 2) % 3;
    if (p1 & PAD_DOWN) menuSelection = (menuSelection + 1) % 3;
    
    if (p1 & PAD_CROSS) {
        switch (menuSelection) {
            case 0: currentMode = MODE_SOLO; currentState = STATE_SOLO; break;
            case 1: currentMode = MODE_COOP; currentState = STATE_COOP; break;
            case 2: currentMode = MODE_VS;   currentState = STATE_VS;   break;
        }
        initGame(currentMode);
    }
}

// Lógica del modo COOP
void updateCoop() {
    int p1 = readPad(0);
    int p2 = readPad(1);
    
    // Ambos controlan su Pac-Man
    updatePacman(0, p1);
    updatePacman(1, p2);
    updateGhosts();
    
    // Si ambos mueren -> Game Over
    if (!isPacmanAlive(0) && !isPacmanAlive(1)) {
        currentState = STATE_GAMEOVER;
    }
    
    // Si están cerca, pueden revivirse
    if (canRevive(0, 1)) {
        revivePlayer(0);
        revivePlayer(1);
    }
    
    if (p1 & PAD_START || p2 & PAD_START) {
        currentState = STATE_MENU;
    }
}

// Lógica del modo VS
void updateVS() {
    int p1 = readPad(0); // Pac-Man
    int p2 = readPad(1); // Fantasma controlado
    
    updatePacman(0, p1);
    updateGhostControlled(p2); // P2 mueve al fantasma principal
    updateGhostsAI();          // los otros 3 con IA
    
    if (!isPacmanAlive(0)) {
        currentState = STATE_GAMEOVER;
    }
    
    if (p1 & PAD_START || p2 & PAD_START) {
        currentState = STATE_MENU;
    }
}

int main(int argc, char *argv[]) {
    SifInitRpc(0);
    initPads();
    initGraphics();
    initGame(MODE_NONE);
    
    printf("Pac-Man 3D PS2 iniciado\n");
    
    while (1) {
        switch (currentState) {
            case STATE_MENU:     updateMenu();     break;
            case STATE_SOLO:     updateSolo();     break;
            case STATE_COOP:     updateCoop();     break;
            case STATE_VS:       updateVS();       break;
            case STATE_GAMEOVER:
                if (readPad(0) & PAD_CROSS) currentState = STATE_MENU;
                break;
        }
        renderFrame();
    }
    return 0;
}