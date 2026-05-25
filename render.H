#ifndef RENDER_H
#define RENDER_H

#include <stdbool.h>

#define COLS 6
#define ROWS 6

void RenderInit(void);
void RenderClose(void);
bool RenderShouldClose(void);

int  RenderFrame(int grid[ROWS][COLS], int currentPlayer, bool gameOver);
void DrawBoard(int grid[ROWS][COLS]);
void ShowWinnerBanner(int player);
void ShowDrawBanner(void);
void HighlightColumn(int col);
int  GetClickedColumn(int mouseX);
void RenderUpdateScore(int s1, int s2);
void RenderStartFall(int col, int targetRow, int player);
bool RenderIsAnimating(void);

#endif