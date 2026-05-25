/*
 * render.c — Partie B : Plateau de Jeu Interactif
 * Puissance 4 (6×6) — Avec animation de chute des pions
 */

#include "render.h"
#include <raylib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

/* ─────────────────────────────────────────────
   Constantes graphiques
   ───────────────────────────────────────────── */

#define CELL_SIZE       80
#define PIECE_RADIUS    32
#define BOARD_OFFSET_X  20
#define BOARD_OFFSET_Y  140

#define SCREEN_WIDTH    (COLS * CELL_SIZE + BOARD_OFFSET_X * 2)
#define SCREEN_HEIGHT   (ROWS * CELL_SIZE + BOARD_OFFSET_Y + 40)

#define FALL_SPEED      18.0f   /* pixels par frame */

/* Couleurs */
static const Color COLOR_BG           = {  22,  22,  35, 255 };
static const Color COLOR_BOARD        = {  25,  70, 160, 255 };
static const Color COLOR_BOARD_BORDER = {  20,  55, 130, 255 };
static const Color COLOR_CELL_EMPTY   = {  15,  25,  55, 255 };
static const Color COLOR_HOVER_CELL   = {  30,  50,  90, 255 };
static const Color COLOR_PLAYER1      = { 220,  50,  50, 255 };
static const Color COLOR_PLAYER1_MID  = { 200,  80,  80, 255 };
static const Color COLOR_PLAYER1_SHIN = { 240, 140, 140, 255 };
static const Color COLOR_PLAYER2      = { 230, 160,  20, 255 };
static const Color COLOR_PLAYER2_MID  = { 210, 140,  40, 255 };
static const Color COLOR_PLAYER2_SHIN = { 250, 210, 100, 255 };
static const Color COLOR_WHITE        = { 240, 240, 250, 255 };
static const Color COLOR_MUTED        = { 160, 160, 190, 255 };
static const Color COLOR_BAR_BG       = {  40,  40,  60, 255 };
static const Color COLOR_TOPBAR_BG    = {  30,  30,  48, 255 };

/* ─────────────────────────────────────────────
   Animation de chute
   ───────────────────────────────────────────── */

typedef struct {
    bool  active;       /* animation en cours ? */
    int   col;          /* colonne du pion      */
    int   targetRow;    /* ligne d'arrivée      */
    int   player;       /* joueur 1 ou 2        */
    float currentY;     /* position Y actuelle  */
    float targetY;      /* position Y finale    */
} FallingPiece;

static FallingPiece falling = { false, 0, 0, 0, 0.0f, 0.0f };

/* ─────────────────────────────────────────────
   Variables internes
   ───────────────────────────────────────────── */

static int hoveredColumn = -1;
static int score1        = 0;
static int score2        = 0;

/* ─────────────────────────────────────────────
   Utilitaires locaux
   ───────────────────────────────────────────── */

static int ScreenXToColumn(int mouseX)
{
    int x = mouseX - BOARD_OFFSET_X;
    if (x < 0 || x >= COLS * CELL_SIZE) return -1;
    return x / CELL_SIZE;
}

static int CellCenterX(int col)
{
    return BOARD_OFFSET_X + col * CELL_SIZE + CELL_SIZE / 2;
}

static int CellCenterY(int row)
{
    return BOARD_OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2;
}

static void DrawPiece(int cx, int cy, Color base, Color mid, Color shine)
{
    DrawCircle(cx + 2, cy + 3, PIECE_RADIUS, (Color){0, 0, 0, 80});
    DrawCircle(cx, cy, PIECE_RADIUS, base);
    DrawCircleLines(cx, cy, PIECE_RADIUS - 6, mid);
    DrawCircleLines(cx, cy, PIECE_RADIUS - 7, mid);
    DrawCircle(cx - 9, cy - 9, 9, shine);
    DrawCircle(cx - 6, cy - 6, 4, COLOR_WHITE);
}

static void DrawAvatar(int cx, int cy, int radius,
                       Color color, const char *initial)
{
    DrawCircle(cx, cy, radius, color);
    DrawCircle(cx, cy, radius - 3,
               (Color){color.r/2, color.g/2, color.b/2, 255});
    DrawCircle(cx, cy, radius - 5, color);
    int tw = MeasureText(initial, 16);
    DrawText(initial, cx - tw/2, cy - 9, 16, COLOR_WHITE);
}

/* ─────────────────────────────────────────────
   Cycle de vie
   ───────────────────────────────────────────── */

void RenderInit(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Puissance 4");
    SetTargetFPS(60);
}

void RenderClose(void)
{
    CloseWindow();
}

bool RenderShouldClose(void)
{
    return WindowShouldClose();
}

/* ─────────────────────────────────────────────
   Barre du haut
   ───────────────────────────────────────────── */

static void DrawTopBar(int currentPlayer)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, 130, COLOR_TOPBAR_BG);

    const char *title = "A vous de jouer..";
    int tw = MeasureText(title, 18);
    DrawText(title, (SCREEN_WIDTH - tw) / 2, 12, 18,
             (currentPlayer == 1) ? COLOR_PLAYER1 : COLOR_PLAYER2);

    int barX = 55;
    int barY = 48;
    int barW = SCREEN_WIDTH - 110;
    int barH = 14;

    DrawRectangleRounded(
        (Rectangle){barX, barY, barW, barH}, 0.5f, 8, COLOR_BAR_BG);

    int total = score1 + score2;
    float ratio = (total == 0) ? 0.5f : (float)score1 / total;
    if (ratio < 0.05f) ratio = 0.05f;
    if (ratio > 0.95f) ratio = 0.95f;

    int redW = (int)(barW * ratio);
    DrawRectangleRounded(
        (Rectangle){barX, barY, redW, barH}, 0.5f, 8, COLOR_PLAYER1);
    DrawRectangleRounded(
        (Rectangle){barX + redW, barY, barW - redW, barH},
        0.5f, 8, COLOR_PLAYER2);

    int cursorX = barX + redW;
    DrawCircle(cursorX, barY + barH/2, barH/2 + 3,
               (currentPlayer == 1) ? COLOR_PLAYER1 : COLOR_PLAYER2);
    DrawCircle(cursorX, barY + barH/2, barH/2, COLOR_WHITE);

    DrawAvatar(barX - 22, barY + barH/2, 20, COLOR_PLAYER1, "V");
    DrawAvatar(barX + barW + 22, barY + barH/2, 20, COLOR_PLAYER2, "F");

    DrawText("Vous",   barX - 36,        barY + barH + 14, 13, COLOR_MUTED);
    DrawText("Facile", barX + barW + 4,  barY + barH + 14, 13, COLOR_MUTED);

    DrawCircle(SCREEN_WIDTH / 2, 36, 5,
               (currentPlayer == 1) ? COLOR_PLAYER1 : COLOR_PLAYER2);
}

/* ─────────────────────────────────────────────
   Grille principale
   ───────────────────────────────────────────── */

void DrawBoard(int grid[ROWS][COLS])
{
    ClearBackground(COLOR_BG);

    DrawRectangleRounded(
        (Rectangle){BOARD_OFFSET_X-10, BOARD_OFFSET_Y-10,
                    COLS*CELL_SIZE+20, ROWS*CELL_SIZE+20},
        0.05f, 8, COLOR_BOARD_BORDER);
    DrawRectangleRounded(
        (Rectangle){BOARD_OFFSET_X-6, BOARD_OFFSET_Y-6,
                    COLS*CELL_SIZE+12, ROWS*CELL_SIZE+12},
        0.05f, 8, COLOR_BOARD);

    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            int cx = CellCenterX(col);
            int cy = CellCenterY(row);

            Color cellBg = (col == hoveredColumn && !falling.active)
                           ? COLOR_HOVER_CELL : COLOR_CELL_EMPTY;

            DrawCircle(cx, cy, PIECE_RADIUS + 4, COLOR_BOARD);
            DrawCircle(cx, cy, PIECE_RADIUS + 2, cellBg);

            /* Ne pas dessiner la case finale pendant l'animation */
            if (falling.active &&
                col == falling.col && row == falling.targetRow)
                continue;

            if (grid[row][col] == 1)
                DrawPiece(cx, cy, COLOR_PLAYER1,
                          COLOR_PLAYER1_MID, COLOR_PLAYER1_SHIN);
            else if (grid[row][col] == 2)
                DrawPiece(cx, cy, COLOR_PLAYER2,
                          COLOR_PLAYER2_MID, COLOR_PLAYER2_SHIN);
        }
    }

    /* ── Pion en chute ── */
    if (falling.active)
    {
        int cx = CellCenterX(falling.col);
        int cy = (int)falling.currentY;

        if (falling.player == 1)
            DrawPiece(cx, cy, COLOR_PLAYER1,
                      COLOR_PLAYER1_MID, COLOR_PLAYER1_SHIN);
        else
            DrawPiece(cx, cy, COLOR_PLAYER2,
                      COLOR_PLAYER2_MID, COLOR_PLAYER2_SHIN);

        /* Avance la chute */
        falling.currentY += FALL_SPEED;

        /* Arrivée à destination */
        if (falling.currentY >= falling.targetY)
        {
            falling.currentY = falling.targetY;
            falling.active   = false;
        }
    }

    /* Flèche colonne survolée */
    if (hoveredColumn >= 0 && hoveredColumn < COLS && !falling.active)
    {
        int cx = CellCenterX(hoveredColumn);
        int ty = BOARD_OFFSET_Y - 25;
        DrawTriangle(
            (Vector2){cx - 8, ty},
            (Vector2){cx + 8, ty},
            (Vector2){cx,     ty + 14},
            COLOR_WHITE);
    }
}

/* ─────────────────────────────────────────────
   Bannières
   ───────────────────────────────────────────── */

void ShowWinnerBanner(int player)
{
    char msg[64];
    snprintf(msg, sizeof(msg), "Joueur %d a gagne !", player);
    Color bg = (player == 1) ? COLOR_PLAYER1 : COLOR_PLAYER2;

    DrawRectangle(0, SCREEN_HEIGHT/2-55, SCREEN_WIDTH, 110,
                  (Color){0,0,0,180});
    DrawRectangleRounded(
        (Rectangle){20, SCREEN_HEIGHT/2-45, SCREEN_WIDTH-40, 90},
        0.2f, 8, bg);

    int tw = MeasureText(msg, 32);
    DrawText(msg, (SCREEN_WIDTH-tw)/2, SCREEN_HEIGHT/2-16, 32, COLOR_WHITE);

    int tw2 = MeasureText("Appuyez sur R pour rejouer", 16);
    DrawText("Appuyez sur R pour rejouer",
             (SCREEN_WIDTH-tw2)/2, SCREEN_HEIGHT/2+22, 16, COLOR_WHITE);
}

void ShowDrawBanner(void)
{
    DrawRectangle(0, SCREEN_HEIGHT/2-55, SCREEN_WIDTH, 110,
                  (Color){0,0,0,180});
    DrawRectangleRounded(
        (Rectangle){20, SCREEN_HEIGHT/2-45, SCREEN_WIDTH-40, 90},
        0.2f, 8, (Color){60,60,90,255});

    const char *msg = "Match nul !";
    int tw = MeasureText(msg, 32);
    DrawText(msg, (SCREEN_WIDTH-tw)/2, SCREEN_HEIGHT/2-16, 32, COLOR_WHITE);

    int tw2 = MeasureText("Appuyez sur R pour rejouer", 16);
    DrawText("Appuyez sur R pour rejouer",
             (SCREEN_WIDTH-tw2)/2, SCREEN_HEIGHT/2+22, 16, COLOR_MUTED);
}

/* ─────────────────────────────────────────────
   Détection clic
   ───────────────────────────────────────────── */

void HighlightColumn(int col)      { hoveredColumn = col; }
void RenderUpdateScore(int s1, int s2) { score1 = s1; score2 = s2; }

int GetClickedColumn(int mouseX)
{
    return ScreenXToColumn(mouseX);
}

/* Retourne true si une animation est en cours */
bool RenderIsAnimating(void)
{
    return falling.active;
}

/*
 * RenderStartFall(col, targetRow, player)
 * Démarre l'animation de chute d'un pion.
 * À appeler depuis main.c juste après avoir posé le pion dans la grille.
 */
void RenderStartFall(int col, int targetRow, int player)
{
    falling.active    = true;
    falling.col       = col;
    falling.targetRow = targetRow;
    falling.player    = player;
    falling.currentY  = (float)(BOARD_OFFSET_Y + CELL_SIZE / 2);
    falling.targetY   = (float)CellCenterY(targetRow);
}

/* ─────────────────────────────────────────────
   Fonction principale — une frame complète
   ───────────────────────────────────────────── */

int RenderFrame(int grid[ROWS][COLS], int currentPlayer, bool gameOver)
{
    int clickedCol = -1;

    int mouseX = GetMouseX();

    /* Hover seulement si pas d'animation en cours */
    if (!falling.active)
        HighlightColumn(GetClickedColumn(mouseX));

    /* Clic accepté seulement si pas d'animation en cours */
    if (!gameOver && !falling.active &&
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        clickedCol = GetClickedColumn(mouseX);

    BeginDrawing();
    DrawBoard(grid);
    DrawTopBar(currentPlayer);
    EndDrawing();

    return clickedCol;
}