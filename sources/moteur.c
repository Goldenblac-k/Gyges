#include <stdlib.h>
#include <stdbool.h>
#include "board.h"

/*--------------------------------------------*/
/* INITIALISATION DES CONSTANTES ET VARIABLES */
/*--------------------------------------------*/

#define _BOARD_H_           //
#define DIMENSION 6         //
#define NB_SIZE 3           // Constantes du jeu
#define NB_PLAYERS 2        //
#define NB_INITIAL_PIECES 2 //

#define MEMORY_TEMP 100 // Espace prevue pour l'historique des deplacements de la piece selectionnee

int init[2][3] = {  // Initialise le nombre de pieces de chaque taille pour chaque joueur
    {NB_INITIAL_PIECES, NB_INITIAL_PIECES, NB_INITIAL_PIECES},
    {NB_INITIAL_PIECES, NB_INITIAL_PIECES, NB_INITIAL_PIECES}
};

typedef struct piece_s {                    //
    int size;                               //
    player owner;                           //
    int current_x;                          //
    int current_y;                          //
    int last_x;                             //
    int last_y;                             // Structure des pieces du jeu
    direction last_direction[MEMORY_TEMP];  //
    int last_direction_index;               //
    int first_x;                            //
    int first_y;                            //
    int movement_left;                      //
} piece;                                    //

typedef struct board_s{                 //
    size plateau[DIMENSION][DIMENSION]; //
    player winner;                      // Structure du gestionnaire de jeu
    piece current_piece;                //
}* board;                               //

/*---------------------------*/
/* DECLARATION DES FONCTIONS */
/*---------------------------*/

bool is_setup_phase(){
    /*
    Sortie : (none) (bool) : Si la phase d'initialisation est toujours en cours

    Renvoie un boolean traduisant que la phase d'initialisation est toujours en cours ou non
    */ 

    for (int i = 0; i < NB_PLAYERS; i++) {  // parcours le tableau 
        for (int j = 0; j < NB_SIZE; j++) { // de pieces
            if (init[i][j] > 0) return true;    // s'il reste au moins une piece a placer
        }
    }
    return false;   // si toutes les pieces sont placees
}

int starting_line(player p, board game) {
    /*
    Entree : p      (player) : Joueur actuel
             game   (board)  : Gestionnaire de jeu

    Sortie : (none) (int)    : Ligne de pieces la plus proche du camp du joueur

    Renvoie la ligne de pieces la plus proche du joueur concerne
    */

    if (p == SOUTH_P) return southmost_occupied_line(game);
    else return northmost_occupied_line(game);
}

player next_player(player current_player) {
    /*
    Entree : current_player (player) : Joueur actuel

    Sortie : (none)         (player) : Joueur suivant

    Renvoie le joueur qui suit le joueur actuel
    */

    return (current_player == SOUTH_P) + 1;
}

board new_game() {
    /*
    Sortie : game (board) : Nouveau gestionnaire de jeu

    Renvoie un nouveau jeu
    */
    
    board game = malloc(sizeof(struct board_s));    // Initialise le
    if (game == NULL) return NULL;                  // gestionnaire

    for (int i = 0; i < DIMENSION; i++) {       //
        for (int j = 0; j < DIMENSION; j++) {   //
            game->plateau[i][j] = NONE;         // Met le plateau a vide
        }                                       //
    }                                           // 

    game->winner = NO_PLAYER;

    piece p = {                     //
        size: NONE,                 //
        owner: NO_PLAYER,           //
        current_x: -1,              //
        current_y: -1,              //
        last_x: -1,                 //
        last_y: -1,                 // Initialise la piece
        last_direction: {},         // selectionnee a vide
        last_direction_index: -1,   //
        first_x: -1,                //
        first_y: -1,                //
        movement_left: -1           //
    };                              //
    game->current_piece = p;        //

    return game;
}

board copy_game(board original_game) {
    /*
    Entree : original_game (board) : Gestionnaire de jeu

    Sortie : copy          (board) : Copie du gestionnaire de jeu

    Cree et renvoie une copie de l'etat du jeu
    */

    board copy = malloc(sizeof(struct board_s));    // Initialise le
    if (copy == NULL) return NULL;                  // gestionnaire
    
    for (int i = 0; i < DIMENSION; i++) {                       //
        for (int j = 0; j < DIMENSION; j++) {                   //
            copy->plateau[i][j] = original_game->plateau[i][j]; // Copie le plateau du jeu
        }                                                       //
    }                                                           //

    copy->winner = original_game->winner;
    copy->current_piece = original_game->current_piece;

    return copy;
}

void destroy_game(board game) {
    /*
    Entree : game (board) : gestionnaire de jeu

    Libere l'ensemble des espaces memoires du jeu
    */
    
    free(game);
}

bool is_current_piece(board game){
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (bool)  : Si une piece est actuellement selectionnee

    Renvoie un boulean traduisant si une piece est actuellement selectionnee ou non
    */
    
    return game->current_piece.owner != NO_PLAYER;
}

size get_piece_size(board game, int line, int column) {
    /*
    Entree : game   (board) : Gestionnaire de jeu
             line   (int)   : Ligne cible
             column (int)   : Colonne cible

    Sortie : (none) (size)  : Taille de la piece cible
    */
    
    return game->plateau[line][column];
}

player get_winner(board game) {
    /*
    Entree : game        (board)  : Gestionnaire de jeu

    Sortie : game.winner (player) : Gagnant de la partie

    Renvoie le gagnant de la partie s'il y en a un, sinon renvoie NO_PLAYER
    */
    
    return game->winner;
}

int southmost_occupied_line(board game) {
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (int)   : Ligne de pieces la plus proche du camp sud

    Renvoie la ligne de pieces la plus proche du camp sud
    */
    
    for (int i = DIMENSION - 1; i >= 0; i--) {  // Parcours le plateau
        for (int j = 0; j < DIMENSION; j++) {   // de bas en haut
            if (game->plateau[i][j] != NONE) return i;  // S'il y a une piece sur cet emplacement
        }
    }

    return -1;  // S'il n'y a aucune piece sur le plateau
}

int northmost_occupied_line(board game) {
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (int)   : Ligne de pieces la plus proche du camp nord

    Renvoie la ligne de pieces la plus proche du camp nord
    */

    for (int i = 0; i < DIMENSION - 1; i++) {   // Parcours le plateau
        for (int j = 0; j < DIMENSION; j++) {   // de haut en bas
            if (game->plateau[i][j] != NONE) return i;  // S'il y a une piece sur cet emplacement
        }
    }

    return -1;  // S'il n'y a aucune piece sur le plateau
}

player picked_piece_owner(board game) {
    /*
    Entree : game   (board)  : Gestionnaire de jeu

    Sortie : (none) (player) : Joueur actuel

    Renvoie le joueur a laquelle appartient la piece selectionnee, ou NO_PLAYER s'il n'y en a pas
    */
    
    return game->current_piece.owner;
}

size picked_piece_size(board game) {
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (size)  : Taille de la piece selectionnee

    Renvoie la taille de la piece selectionnee, ou NONE s'il n'y en a pas
    */

    return game->current_piece.size;
}

int picked_piece_line(board game) {
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (int)   : Ligne actuelle de la piece selectionnee

    Renvoie la ligne actuelle de la piece selectionnee, ou -1 s'il n'y en a pas
    */

    return game->current_piece.current_x;
}

int picked_piece_column(board game) {
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (int)   : Colonne actuelle de la piece selectionnee

    Renvoie la colonne actuelle de la piece selectionnee, ou -1 s'il n'y en a pas
    */

    return game->current_piece.current_y;
}

int movement_left(board game) {
    /*
    Entree : game   (board) : Gestionnaire de jeu

    Sortie : (none) (int)   : Mouvements restants pour la piece selectionnee

    Renvoie le nombre de mouvements possibles pour la piece selectionnee, ou -1 s'il n'y en a pas
    */

    return game->current_piece.movement_left;
}

int nb_pieces_available(board game, size piece, player player) {
    /*
    Entree : game   (board)  : Gestionnaire de jeu
             piece  (size)   : Taille de la piece voulue
             player (player) : Joueur ayant a placer la piece voulue

    Sortie : (none) (int)    : Nombre de pieces restantes

    Renvoie le nombre de pieces non placees de taille voulue pour un joueur voulue
    */

    return init[player-1][piece-1];
}

return_code place_piece(board game, size piece, player player, int column) {
    /*
    Entree : game   (board)       : Gestionnaire de jeu
             piece  (size)        : Taille de la piece a placer
             player (player)      : Joueur placant la piece
             column (int)         : Colonne sur laquelle placer la piece

    Sortie : (none) (return_code) : Code de validation du placement

    Renvoie un code selon les cas d'erreurs possibles, sinon renvoie OK
    */

    if (player == NO_PLAYER || piece == NONE) return PARAM; // Pas de joueur ou aucune piece
    if (column < 0 || column >= DIMENSION) return PARAM;    // En dehors du plateau
    if (nb_pieces_available(game, piece, player) == 0) return FORBIDDEN;    // Nombre de pieces restantes pour un joueur et une taille donnee

    int line;                           //
    if (player == NORTH_P) line = 0;    // Ligne de placement selon le joueur
    else line = DIMENSION - 1;          //

    if (game->plateau[line][column] != NONE) return EMPTY;  // Emplacement deja occupe
    
    game->plateau[line][column] = piece;
    init[player-1][piece-1]--;

    return OK;
}

return_code pick_piece(board game, player current_player, int line, int column) {
    /*
    Entree : game           (board)       : Gestionnaire de jeu
             current_player (player)      : Joueur actuel
             line           (int)         : Ligne ou selectionner la piece
             column         (int)         : Colonne ou selectionner la piece

    Sortie : (none)         (return_code) : Code de verification de la selection

    Renvoie un code selon les cas d'erreurs possibles, sinon renvoie OK
    */

    if (is_setup_phase(game) || get_winner(game) != NO_PLAYER) return FORBIDDEN;    // Si la phase de placement est toujours en cours ou s'il y a deja un gagnant
    if (current_player == NO_PLAYER) return PARAM;  // S'il n'y a pas de joueur actuel
    if (line < 0 || line >= DIMENSION || column < 0 || column >= DIMENSION) return PARAM;   // Si les coordonnees sont en dehors du plateau
    if (game->plateau[line][column] == NONE) return EMPTY;  // S'il n'y a aucune piece aux coordonnees indiquees
    if (line != starting_line(current_player, game)) return FORBIDDEN;  // Si la ligne donnee n'est pas celle contenant les pieces au plus proche du camp du joueur
    
    piece p = {                             //
        size: game->plateau[line][column],  //
        owner: current_player,              //
        current_x: line,                    //
        current_y: column,                  //
        last_x: line,                       // Initialise la piece selectionnee
        last_y: column,                     //
        first_x: line,                      //
        first_y: column,                    //
        movement_left: p.size               //
    };                                      //

    game->current_piece = p;
    game->plateau[line][column] = NONE; // Laisse la case de la piece selectionnee a vide

    return OK;
}

bool is_move_possible(board game, direction direction){
    /*
    Entree : game      (board)     : Gestionnaire de jeu
             direction (direction) : Direction souhaitee

    Sortie : (none)    (bool)      : Si le deplacement est possible

    Renvoie un boolean traduisant si le deplacement de la piece selectionnee est possible dans la direction donnee
    */

    int line = picked_piece_line(game);
    int column = picked_piece_column(game);

    if (game->current_piece.owner == SOUTH_P && line == 0 && direction == GOAL &&                                       //
        (movement_left(game) == 1 || (movement_left(game) == 0 && game->plateau[line][column] == ONE))) return true;    // S'il est possible d'utiliser GOAL + avec 1
    if (game->current_piece.owner == NORTH_P && line == DIMENSION - 1 && direction == GOAL &&                           // deplacement restant ou s'il y a rebond sur un ONE
        (movement_left(game) == 1 || (movement_left(game) == 0 && game->plateau[line][column] == ONE))) return true;    //

    if (direction == NORTH && game->current_piece.last_direction[game->current_piece.last_direction_index] == SOUTH) return false;  //
    if (direction == SOUTH && game->current_piece.last_direction[game->current_piece.last_direction_index] == NORTH) return false;  // EmpÃªche de retourner sur la
    if (direction == WEST && game->current_piece.last_direction[game->current_piece.last_direction_index] == EAST) return false;    // case d'ou la piece vient
    if (direction == EAST && game->current_piece.last_direction[game->current_piece.last_direction_index] == WEST) return false;    //

    if (movement_left(game) > 1){                                                                                   //
        if (direction == GOAL) return false;                                                                        //
        if (direction == NORTH && line > 0 && game->plateau[line - 1][column] != NONE) return false;                // S'il y a plus d'un deplacement 
        if (direction == SOUTH && line < DIMENSION - 1 && game->plateau[line + 1][column] != NONE) return false;    // restant et que les cases
        if (direction == EAST && column < DIMENSION - 1 && game->plateau[line][column + 1] != NONE) return false;   // cibles ne sont pas vides
        if (direction == WEST && column > 0 && game->plateau[line][column - 1] != NONE) return false;               //
    }                                                                                                               //
    
    if (line > 0 && direction == NORTH) return true;                //
    if (line < DIMENSION - 1 && direction == SOUTH) return true;    // Si le deplacement ne sort pas la
    if (column < DIMENSION - 1 && direction == EAST) return true;   // piece selectionnee du plateau
    if (column > 0 && direction == WEST) return true;               //

    return false;   // S'il y a une condition imprevue
}

return_code move_piece(board game, direction direction) {
    /*
    Entree : game      (board)     : Gestionnaire de jeu
             direction (direction) : Direction souhaitee

    Sortie : (none)    (return_code) : Code de verification du deplacement

    Renvoie un code selon les cas d'erreurs possibles, sinon renvoie OK
    */

    if (!is_current_piece(game)) return EMPTY;  // S'il n'y a pas de piece selectionnee
    
    int line = picked_piece_line(game);
    int column = picked_piece_column(game);

    if (!is_move_possible(game, direction)){        //
        if (direction == GOAL) return FORBIDDEN;    // Differencie l'impossibilite de
        else return PARAM;                          // deplacement s'il s'agit d'un GOAL
    }                                               //

    if ((game->current_piece.movement_left == 1 ||                                                                  //
        (game->current_piece.movement_left == 0 && game->plateau[line][column] == ONE)) && direction == GOAL){      //
        game->winner = game->current_piece.owner;                                                                   // Cas ou le GOAL
        game->current_piece.movement_left = -1;                                                                     // est possible
        return OK;                                                                                                  //
    }                                                                                                               //

    if (game->current_piece.movement_left == 0 &&                               //
        game->plateau[line][column] != NONE){                                   // Cas de prevention
            game->current_piece.movement_left = game->plateau[line][column];    // d'un rebond
    }                                                                           //

    game->current_piece.last_x = line;      // Met a jour la
    game->current_piece.last_y = column;    // position precedente
    
    if (direction == NORTH){                        //
        game->current_piece.current_x = line - 1;   //
        game->current_piece.movement_left--;        //
    }                                               //
    if (direction == SOUTH){                        //
        game->current_piece.current_x = line + 1;   //
        game->current_piece.movement_left--;        //
    }                                               // Deplace les coordonnees "theoriques"
    if (direction == EAST){                         // de la piece selectionnee
        game->current_piece.current_y = column + 1; //
        game->current_piece.movement_left--;        //
    }                                               //
    if (direction == WEST){                         //
        game->current_piece.current_y = column - 1; //
        game->current_piece.movement_left--;        //
    }                                               //

    if (game->current_piece.movement_left == 0 &&                                               //
        game->plateau[game->current_piece.current_x][game->current_piece.current_y] == NONE){   // S'il n'y a plus aucun deplacement et que
            game->current_piece.movement_left = -1;                                             // la case est vide, met fin au deplacement
    }                                                                                           //

    game->current_piece.last_direction_index++;                                                 // Met a jour l'historique
    game->current_piece.last_direction[game->current_piece.last_direction_index] = direction;   // des deplacements

    if (game->current_piece.movement_left == -1){   // Pose la piece selectionnee sur la case vide
        game->plateau[game->current_piece.current_x][game->current_piece.current_y] = game->current_piece.size;

        piece p = {
            size: NONE,
            owner: NO_PLAYER,
            current_x: -1,
            current_y: -1,
            last_x: -1,
            last_y: -1,
            last_direction: {},
            last_direction_index: -1,
            first_x: -1,
            first_y: -1,
            movement_left: -1
        };
        game->current_piece = p;
    }

    return OK;
}

return_code swap_piece(board game, int target_line, int target_column) {
    /*
    Entree : game          (board)       : Gestionnaire de jeu
             target_line   (int)         : Ligne cible
             target_column (int)         : Colonne cible

    Sortie : (none)        (return_code) : Code de verification de l'echange et du replacement

    Renvoie un code selon les cas d'erreurs possibles, sinon renvoie OK
    */

    if (movement_left(game) != 0) return EMPTY; // S'il ne s'agit pas du dernier coup
    if (target_line < 0 || target_line >= DIMENSION ||                  // Si les coordonnees cibles
        target_column < 0 || target_column >= DIMENSION) return PARAM;  // sont en dehors du plateau
    if (game->plateau[target_line][target_column] != NONE) return FORBIDDEN;    // Si la case cible n'est pas vide

    game->plateau[target_line][target_column] = game->plateau[picked_piece_line(game)][picked_piece_column(game)];  // Place la piece echangee
    game->plateau[picked_piece_line(game)][picked_piece_column(game)] = picked_piece_size(game);    // Place la piece selectionnee

    piece p = {                     //
        size: NONE,                 //
        owner: NO_PLAYER,           //
        current_x: -1,              //
        current_y: -1,              //
        last_x: -1,                 //
        last_y: -1,                 // Reinitialise la piece 
        last_direction: {},         // selectionnee a vide
        last_direction_index: -1,   //
        first_x: -1,                //
        first_y: -1,                //
        movement_left: -1           //
    };                              //
    game->current_piece = p;        //

    return OK;
}

return_code cancel_movement(board game) {
    /*
    Entree : game   (board)       : Gestionnaire de jeu

    Sortie : (none) (return_code) : Code de verification de la selection

    Renvoie un code selon les cas d'erreurs possibles, sinon renvoie OK
    */

    if (!is_current_piece(game)) return EMPTY;  // S'il n'y a aucune piece selectionnee

    game->plateau[game->current_piece.first_x][game->current_piece.first_y] = picked_piece_size(game);  // Replace la piece selectionnee a ses coordonnees d'origine

    piece p = {                     //
        size: NONE,                 //
        owner: NO_PLAYER,           //
        current_x: -1,              //
        current_y: -1,              //
        last_x: -1,                 //
        last_y: -1,                 // Reinitialise la piece 
        last_direction: {},         // selectionnee a vide
        last_direction_index: -1,   //
        first_x: -1,                //
        first_y: -1,                //
        movement_left: -1           //
    };                              //
    game->current_piece = p;        //

    return OK;
}

return_code cancel_step(board game) {
    /*
    Entree : game   (board)       : Gestionnaire de jeu

    Sortie : (none) (return_code) : Code de verification de la selection

    Renvoie un code selon les cas d'erreurs possibles, sinon renvoie OK
    */

    if (!is_current_piece(game)) return EMPTY;  // S'il n'y a aucune piece de selectionnee

    if (game->current_piece.movement_left == game->current_piece.size -1) cancel_movement(game);    // S'il s'agit du premier deplacement, annule completement
    else {
        int line = picked_piece_line(game);
        int column = picked_piece_column(game);

        if (game->current_piece.last_direction[game->current_piece.last_direction_index] == NORTH){ //
            line--;                                                                                 //
        }                                                                                           //
        if (game->current_piece.last_direction[game->current_piece.last_direction_index] == SOUTH){ //
            line++;                                                                                 //
        }                                                                                           // Calcule la position precedente
        if (game->current_piece.last_direction[game->current_piece.last_direction_index] == EAST){  // de l'actuelle precedente
            column--;                                                                               //
        }                                                                                           //
        if (game->current_piece.last_direction[game->current_piece.last_direction_index] == WEST){  //
            column++;                                                                               //
        }                                                                                           //

        piece p = {                                                             //
            size: game->current_piece.size,                                     //
            owner: game->current_piece.owner,                                   //
            current_x: game->current_piece.last_x,                              //
            current_y: game->current_piece.last_y,                              //
            last_x: line,                                                       //
            last_y: column,                                                     //
            last_direction_index: game->current_piece.last_direction_index - 1, // Redefini la piece selectionnee
            first_x: game->current_piece.first_x,                               // a son etat precedent
            first_y: game->current_piece.first_y,                               //
            movement_left: game->current_piece.movement_left + 1                //
        };                                                                      //
        for (int i = 0; i < game->current_piece.last_direction_index; i++){     //
            p.last_direction[i] = game->current_piece.last_direction[i];        //
        }                                                                       //
        game->current_piece = p;                                                //
    }

    return OK;
}