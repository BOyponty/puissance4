/*
 * main.c — Point d'entrée du jeu
 * Relie menu.c et render.c ensemble
 */

#include "raylib.h"
#include "menu.h"
#include "render.h"
#include <stdbool.h>
#include <string.h>

int main(void)
{
    /* Ouvre la fenêtre UNE seule fois */
    InitWindow(520, 700, "Puissance 4");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        /* ── 1. Menu principal ── */
        GameMode mode = MenuShowMain();
        if (mode == MODE_NONE) break;

        /* ── 2. Saisie des noms ── */
        PlayerInfo info = {0};
        info.mode = mode;
        if (!MenuShowNameInput(&info)) break;

        /* ── 3. Annonce du premier joueur ── */
        MenuShowActivePlayer(info.name1, 1);

        /* ── 4. Boucle de jeu ── */
        int  grid[ROWS][COLS] = {0};
        int  currentPlayer    = 1;
        bool gameOver         = false;
        int  winner           = 0;
        int  score1 = 0, score2 = 0;

        while (!WindowShouldClose() && !gameOver)
        {
            if (IsKeyPressed(KEY_R))
            {
                memset(grid, 0, sizeof(grid));
                currentPlayer = 1;
                winner        = 0;
            }

            int col = RenderFrame(grid, currentPlayer, gameOver);

            if (col != -1 && !RenderIsAnimating())
            {
                for (int r = ROWS - 1; r >= 0; r--)
                {
                    if (grid[r][col] == 0)
                    {
                        grid[r][col] = currentPlayer;
                        RenderStartFall(col, r, currentPlayer);

                        if (currentPlayer == 1) score1++;
                        else                    score2++;

                        currentPlayer = (currentPlayer == 1) ? 2 : 1;
                        break;
                    }
                }
            }

            RenderUpdateScore(score1, score2);
        }

        /* ── 5. Écran de fin ── */
        GameResult result = (winner > 0) ? RESULT_WIN : RESULT_DRAW;
        const char *winnerName = (winner == 1)
                                 ? info.name1 : info.name2;

        bool replay = MenuShowEndScreen(result, winnerName);
        if (!replay) break;
    }

    CloseWindow();
    return 0;
}