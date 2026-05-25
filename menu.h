/*
 * menu.h — Interface publique des menus
 * Puissance 4 (6x6) — Raylib
 *
 * Ce fichier liste toutes les fonctions que les autres fichiers
 * (comme main.c) peuvent utiliser depuis menu.c
 */

#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include "raylib.h"

/* ─────────────────────────────────────────────
   Types publics
   ───────────────────────────────────────────── */

/* Mode de jeu choisi dans le menu principal */
typedef enum {
    MODE_NONE = 0,   /* rien de choisi encore  */
    MODE_PVP  = 1,   /* Joueur contre Joueur   */
    MODE_PVE  = 2    /* Joueur contre Machine  */
} GameMode;

/* Résultat d'une partie */
typedef enum {
    RESULT_WIN  = 1,   /* victoire  */
    RESULT_LOSE = 2,   /* défaite   */
    RESULT_DRAW = 3    /* match nul */
} GameResult;

/* Structure qui contient les infos des joueurs */
typedef struct {
    char name1[32];   /* nom du joueur 1 */
    char name2[32];   /* nom du joueur 2 */
    GameMode mode;    /* PvP ou PvE      */
} PlayerInfo;

/* ─────────────────────────────────────────────
   Fonctions publiques
   ───────────────────────────────────────────── */

/*
 * MenuShowMain()
 * Affiche le menu principal avec les boutons PvP et PvE.
 * Retourne le mode choisi par le joueur (MODE_PVP ou MODE_PVE).
 */
GameMode MenuShowMain(void);

/*
 * MenuShowNameInput(info)
 * Affiche l'écran de saisie des noms des joueurs.
 * Remplit info->name1 et info->name2.
 * Retourne true si le joueur a validé, false s'il a annulé.
 */
bool MenuShowNameInput(PlayerInfo *info);

/*
 * MenuShowActivePlayer(name, player)
 * Affiche brièvement à l'écran quel joueur doit jouer.
 * name   : nom du joueur actif
 * player : 1 (rouge) ou 2 (jaune)
 */
void MenuShowActivePlayer(const char *name, int player);

/*
 * MenuShowEndScreen(result, winnerName)
 * Affiche l'écran de fin (Victoire, Défaite ou Match nul).
 * Retourne true si le joueur veut rejouer, false pour quitter.
 */
bool MenuShowEndScreen(GameResult result, const char *winnerName);

#endif /* MENU_H */