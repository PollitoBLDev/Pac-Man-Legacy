#ifndef GAME_H
#define GAME_H

typedef enum { MODE_NONE, MODE_SOLO, MODE_COOP, MODE_VS } GameMode;

void initGraphics(void);
void initGame(GameMode mode);
void renderFrame(void);

void updateSolo(void);
void updatePacman(int player, int buttons);
void updateGhosts(void);
void updateGhostControlled(int buttons);
void updateGhostsAI(void);

int  isPacmanAlive(int player);
int  canRevive(int p1, int p2);
void revivePlayer(int player);

#endif