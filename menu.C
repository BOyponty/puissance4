/*
 * menu.c — Menus et écrans de l'application
 * Puissance 4 (6x6) — Raylib
 *
 * Ce fichier gère tout ce qui est EN DEHORS de la grille :
 *   - Menu principal (PvP / PvE)
 *   - Saisie des noms
 *   - Affichage du joueur actif
 *   - Écrans de fin (Victoire / Défaite / Nul)
 */

#include "menu.h"
#include "raylib.h"
#include <string.h>
#include <stdio.h>

/* ─────────────────────────────────────────────
   Constantes de mise en page
   ───────────────────────────────────────────── */

#define SCREEN_W     520
#define SCREEN_H     700

/* ─────────────────────────────────────────────
   Palette de couleurs (même style que render.c)
   ───────────────────────────────────────────── */

static const Color C_BG        = {  22,  22,  35, 255 };  /* fond sombre       */
static const Color C_PANEL     = {  30,  30,  48, 255 };  /* panneau foncé     */
static const Color C_BOARD     = {  25,  70, 160, 255 };  /* bleu grille       */
static const Color C_P1        = { 220,  50,  50, 255 };  /* rouge joueur 1    */
static const Color C_P2        = { 230, 160,  20, 255 };  /* jaune joueur 2    */
static const Color C_WHITE     = { 240, 240, 250, 255 };  /* texte blanc       */
static const Color C_MUTED     = { 160, 160, 190, 255 };  /* texte grisé       */
static const Color C_BTN_HOVER = {  50,  50,  80, 255 };  /* bouton survolé    */
static const Color C_INPUT_BG  = {  40,  40,  60, 255 };  /* fond champ texte  */
static const Color C_INPUT_ACT = {  55,  55,  85, 255 };  /* champ actif       */
static const Color C_GREEN     = {  50, 200, 100, 255 };  /* victoire verte    */
static const Color C_DARK_RED  = { 180,  30,  30, 255 };  /* défaite rouge     */

/* ─────────────────────────────────────────────
   Fonctions utilitaires locales (static)
   Ces fonctions sont internes à menu.c.
   Les autres fichiers ne les voient pas.
   ───────────────────────────────────────────── */

/*
 * DrawCenteredText(text, y, size, color)
 * ----------------------------------------
 * Raylib : MeasureText(text, size) → donne la largeur en pixels du texte
 * On divise par 2 et on soustrait de SCREEN_W/2 pour centrer.
 */
static void DrawCenteredText(const char *text, int y,
                              int size, Color color)
{
    int tw = MeasureText(text, size);
    DrawText(text, (SCREEN_W - tw) / 2, y, size, color);
}

/*
 * DrawRoundedButton(rect, label, color, hovered)
 * ------------------------------------------------
 * Dessine un bouton arrondi avec son texte centré.
 * Raylib : DrawRectangleRounded(rect, roundness, segments, color)
 *   roundness : entre 0.0 (carré) et 1.0 (cercle)
 *   segments  : qualité des coins arrondis (8 suffit)
 */
static void DrawRoundedButton(Rectangle rect, const char *label,
                               Color color, bool hovered)
{
    /* Ombre portée */
    DrawRectangleRounded(
        (Rectangle){rect.x + 3, rect.y + 4,
                    rect.width, rect.height},
        0.3f, 8, (Color){0, 0, 0, 80}
    );

    /* Corps du bouton — plus clair si survolé */
    Color btnColor = hovered
        ? (Color){color.r + 30, color.g + 30, color.b + 30, 255}
        : color;
    DrawRectangleRounded(rect, 0.3f, 8, btnColor);

    /* Texte centré dans le bouton */
    int tw   = MeasureText(label, 22);
    int tx   = rect.x + (rect.width  - tw) / 2;
    int ty   = rect.y + (rect.height - 22) / 2;
    DrawText(label, tx, ty, 22, C_WHITE);
}

/*
 * IsButtonHovered(rect)
 * ----------------------
 * Raylib : GetMousePosition() → retourne un Vector2 {x, y}
 * Raylib : CheckCollisionPointRec(point, rect) → true si point dans rect
 */
static bool IsButtonHovered(Rectangle rect)
{
    return CheckCollisionPointRec(GetMousePosition(), rect);
}

/*
 * IsButtonClicked(rect)
 * ----------------------
 * Raylib : IsMouseButtonPressed(MOUSE_LEFT_BUTTON)
 * → true seulement au moment où le bouton est enfoncé (pas maintenu)
 */
static bool IsButtonClicked(Rectangle rect)
{
    return IsButtonHovered(rect) &&
           IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

/*
 * DrawTitle()
 * ------------
 * Dessine le logo "PUISSANCE 4" en haut de l'écran
 * avec les deux pions rouges et jaunes décoratifs.
 */
static void DrawTitle(void)
{
    /* Fond du bandeau titre */
    DrawRectangle(0, 0, SCREEN_W, 110, C_PANEL);

    /* Pion rouge décoratif */
    DrawCircle(SCREEN_W/2 - 130, 55, 28, C_P1);
    DrawCircle(SCREEN_W/2 - 139, 46, 8, (Color){240,140,140,255});

    /* Pion jaune décoratif */
    DrawCircle(SCREEN_W/2 + 130, 55, 28, C_P2);
    DrawCircle(SCREEN_W/2 + 121, 46, 8, (Color){250,210,100,255});

    /* Texte du titre */
    DrawCenteredText("PUISSANCE 4", 38, 30, C_WHITE);
}

/* ─────────────────────────────────────────────
   1. MENU PRINCIPAL
   ───────────────────────────────────────────── */

/*
 * MenuShowMain()
 * ---------------
 * Affiche le menu principal avec deux boutons : PvP et PvE.
 *
 * Boucle Raylib standard :
 *   while (!WindowShouldClose()) {
 *       BeginDrawing();   // début du dessin
 *       ...               // tes dessins ici
 *       EndDrawing();     // fin + affichage à l'écran
 *   }
 */
GameMode MenuShowMain(void)
{
    /* Positions des deux boutons */
    Rectangle btnPvP = { SCREEN_W/2 - 140, 280, 280, 65 };
    Rectangle btnPvE = { SCREEN_W/2 - 140, 380, 280, 65 };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(C_BG);

        /* Titre en haut */
        DrawTitle();

        /* Sous-titre */
        DrawCenteredText("Choisissez un mode de jeu", 160, 20, C_MUTED);

        /* Séparateur décoratif */
        DrawRectangle(SCREEN_W/2 - 80, 195, 160, 3, C_BOARD);

        /* Description PvP */
        DrawCenteredText("Joueur  vs  Joueur", 230, 18, C_WHITE);

        /* Bouton PvP */
        DrawRoundedButton(btnPvP, "PvP - 2 Joueurs",
                          C_P1, IsButtonHovered(btnPvP));

        /* Description PvE */
        DrawCenteredText("Joueur  vs  Machine", 330, 18, C_WHITE);

        /* Bouton PvE */
        DrawRoundedButton(btnPvE, "PvE - vs IA",
                          C_BOARD, IsButtonHovered(btnPvE));

        /* Pied de page */
        DrawCenteredText("Cliquez sur un mode pour commencer",
                         SCREEN_H - 40, 14, C_MUTED);

        EndDrawing();

        /* Vérification des clics */
        if (IsButtonClicked(btnPvP)) return MODE_PVP;
        if (IsButtonClicked(btnPvE)) return MODE_PVE;
    }

    return MODE_NONE;
}

/* ─────────────────────────────────────────────
   2. SAISIE DES NOMS
   ───────────────────────────────────────────── */

/*
 * MenuShowNameInput(info)
 * ------------------------
 * Affiche deux champs texte pour saisir les noms.
 *
 * Raylib pour la saisie clavier :
 *   GetCharPressed()  → retourne le caractère tapé (0 si rien)
 *   IsKeyPressed(KEY) → true si la touche est enfoncée
 *   KEY_BACKSPACE     → touche effacement
 *   KEY_TAB           → passer au champ suivant
 *   KEY_ENTER         → valider
 */
bool MenuShowNameInput(PlayerInfo *info)
{
    /* activeField : 0 = champ nom1, 1 = champ nom2 */
    int activeField = 0;

    /* Positions des champs */
    Rectangle field1 = { SCREEN_W/2 - 160, 270, 320, 52 };
    Rectangle field2 = { SCREEN_W/2 - 160, 400, 320, 52 };
    Rectangle btnOk  = { SCREEN_W/2 - 100, 510, 200, 55 };

    /* Noms par défaut selon le mode */
    if (strlen(info->name1) == 0)
        strcpy(info->name1, "Joueur 1");
    if (strlen(info->name2) == 0)
    {
        if (info->mode == MODE_PVE)
            strcpy(info->name2, "IA");
        else
            strcpy(info->name2, "Joueur 2");
    }

    while (!WindowShouldClose())
    {
        /* ── Gestion clavier ── */
        int key = GetCharPressed();

        while (key > 0)
        {
            /* Ajoute le caractère au champ actif si < 30 lettres */
            if (key >= 32 && key <= 125)
            {
                char *target = (activeField == 0)
                               ? info->name1 : info->name2;
                int len = strlen(target);
                if (len < 30)
                {
                    target[len]     = (char)key;
                    target[len + 1] = '\0';
                }
            }
            key = GetCharPressed(); /* caractère suivant en attente */
        }

        /* Effacement (Backspace) */
        if (IsKeyPressed(KEY_BACKSPACE))
        {
            char *target = (activeField == 0)
                           ? info->name1 : info->name2;
            int len = strlen(target);
            if (len > 0) target[len - 1] = '\0';
        }

        /* TAB → passe au champ suivant */
        if (IsKeyPressed(KEY_TAB))
            activeField = (activeField == 0) ? 1 : 0;

        /* Clic sur un champ → l'active */
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            if (CheckCollisionPointRec(GetMousePosition(), field1))
                activeField = 0;
            if (CheckCollisionPointRec(GetMousePosition(), field2))
                activeField = 1;
        }

        /* ── Dessin ── */
        BeginDrawing();
        ClearBackground(C_BG);

        DrawTitle();
        DrawCenteredText("Entrez vos noms", 155, 22, C_WHITE);
        DrawRectangle(SCREEN_W/2 - 80, 190, 160, 3, C_BOARD);

        /* Label + champ Joueur 1 */
        DrawText("Joueur 1 (Rouge)", field1.x, field1.y - 28, 18, C_P1);
        DrawRectangleRounded(field1, 0.2f, 8,
            activeField == 0 ? C_INPUT_ACT : C_INPUT_BG);
       DrawRectangleRoundedLines(field1, 0.2f, 8, 2.0f,
    activeField == 0 ? C_P1 : C_MUTED);
        DrawText(info->name1,
                 field1.x + 14, field1.y + 14, 20, C_WHITE);

        /* Curseur clignotant champ 1 */
        if (activeField == 0 && ((int)(GetTime() * 2) % 2 == 0))
        {
            int tw = MeasureText(info->name1, 20);
            DrawText("|", field1.x + 14 + tw,
                     field1.y + 14, 20, C_WHITE);
        }

        /* Label + champ Joueur 2 */
        const char *label2 = (info->mode == MODE_PVE)
                             ? "Machine (Jaune)" : "Joueur 2 (Jaune)";
        DrawText(label2, field2.x, field2.y - 28, 18, C_P2);
        DrawRectangleRounded(field2, 0.2f, 8,
            (activeField == 1 && info->mode != MODE_PVE)
            ? C_INPUT_ACT : C_INPUT_BG);

        /* En mode PvE le nom "IA" n'est pas modifiable */
        if (info->mode == MODE_PVE)
        {
            DrawRectangleRoundedLines(field2, 0.2f, 8, 2.0f, C_MUTED);
            DrawText("IA  (automatique)",
                     field2.x + 14, field2.y + 14, 20, C_MUTED);
        }
        else
        {
           DrawRectangleRoundedLines(field2, 0.2f, 8, 2.0f,
    activeField == 1 ? C_P2 : C_MUTED);
            DrawText(info->name2,
                     field2.x + 14, field2.y + 14, 20, C_WHITE);

            /* Curseur clignotant champ 2 */
            if (activeField == 1 && ((int)(GetTime() * 2) % 2 == 0))
            {
                int tw = MeasureText(info->name2, 20);
                DrawText("|", field2.x + 14 + tw,
                         field2.y + 14, 20, C_WHITE);
            }
        }

        /* Bouton Valider */
        DrawRoundedButton(btnOk, "Jouer !",
                          C_BOARD, IsButtonHovered(btnOk));

        /* Aide en bas */
        DrawCenteredText("TAB pour changer de champ  |  ENTREE pour valider",
                         SCREEN_H - 40, 13, C_MUTED);

        EndDrawing();

        /* Validation : bouton ou ENTER */
        if (IsButtonClicked(btnOk) || IsKeyPressed(KEY_ENTER))
        {
            /* Noms vides → noms par défaut */
            if (strlen(info->name1) == 0)
                strcpy(info->name1, "Joueur 1");
            if (strlen(info->name2) == 0)
                strcpy(info->name2,
                       info->mode == MODE_PVE ? "IA" : "Joueur 2");
            return true;
        }
    }

    return false;
}

/* ─────────────────────────────────────────────
   3. AFFICHAGE DU JOUEUR ACTIF
   ───────────────────────────────────────────── */

/*
 * MenuShowActivePlayer(name, player)
 * ------------------------------------
 * Affiche un écran de transition pendant 1.5 secondes
 * pour indiquer à qui c'est le tour de jouer.
 *
 * Raylib :
 *   GetTime() → temps écoulé depuis InitWindow() en secondes (double)
 */
void MenuShowActivePlayer(const char *name, int player)
{
    Color color  = (player == 1) ? C_P1 : C_P2;
    double start = GetTime();

    /* Affiche pendant 1.5 secondes */
    while (!WindowShouldClose() && GetTime() - start < 1.5)
    {
        BeginDrawing();
        ClearBackground(C_BG);

        DrawTitle();

        /* Grand cercle coloré au centre */
        DrawCircle(SCREEN_W/2, SCREEN_H/2 - 30, 70, color);
        DrawCircle(SCREEN_W/2 - 18, SCREEN_H/2 - 48, 18,
                   (player == 1)
                   ? (Color){240,140,140,255}
                   : (Color){250,210,100,255});

        /* Texte "C'est votre tour" */
        DrawCenteredText("C'est votre tour !", SCREEN_H/2 + 55,
                         24, C_WHITE);
        DrawCenteredText(name, SCREEN_H/2 + 90, 28, color);

        EndDrawing();
    }
}

/* ─────────────────────────────────────────────
   4. ÉCRAN DE FIN
   ───────────────────────────────────────────── */

/*
 * MenuShowEndScreen(result, winnerName)
 * ---------------------------------------
 * Affiche l'écran de fin avec le résultat.
 * Retourne true → rejouer, false → quitter.
 */
bool MenuShowEndScreen(GameResult result, const char *winnerName)
{
    Rectangle btnReplay = { SCREEN_W/2 - 150, 480, 140, 55 };
    Rectangle btnQuit   = { SCREEN_W/2 +  10, 480, 140, 55 };

    /* Choix des couleurs et textes selon le résultat */
    Color     accentColor;
    const char *mainTitle;
    const char *emoji;

    switch (result)
    {
        case RESULT_WIN:
            accentColor = C_GREEN;
            mainTitle   = "VICTOIRE !";
            emoji       = "Felicitations";
            break;
        case RESULT_LOSE:
            accentColor = C_DARK_RED;
            mainTitle   = "DEFAITE";
            emoji       = "Meilleure chance la prochaine fois";
            break;
        case RESULT_DRAW:
        default:
            accentColor = C_BOARD;
            mainTitle   = "MATCH NUL";
            emoji       = "Egalite parfaite !";
            break;
    }

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(C_BG);

        DrawTitle();

        /* Bandeau coloré du résultat */
        DrawRectangle(0, 170, SCREEN_W, 100, accentColor);
        DrawCenteredText(mainTitle, 205, 42, C_WHITE);

        /* Nom du gagnant */
        if (result == RESULT_WIN || result == RESULT_LOSE)
        {
            char buf[64];
            snprintf(buf, sizeof(buf), "Gagnant : %s", winnerName);
            DrawCenteredText(buf, 295, 26, C_WHITE);
        }

        /* Sous-texte */
        DrawCenteredText(emoji, 345, 18, C_MUTED);

        /* Séparateur */
        DrawRectangle(SCREEN_W/2 - 100, 385, 200, 3, accentColor);

        /* Statistiques (décoratif) */
        DrawCenteredText("Partie terminee", 410, 16, C_MUTED);

        /* Boutons */
        DrawRoundedButton(btnReplay, "Rejouer",
                          C_BOARD, IsButtonHovered(btnReplay));
        DrawRoundedButton(btnQuit, "Quitter",
                          (Color){60,60,80,255}, IsButtonHovered(btnQuit));

        EndDrawing();

        if (IsButtonClicked(btnReplay)) return true;
        if (IsButtonClicked(btnQuit))   return false;
    }

    return false;
}