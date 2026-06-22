#include <stdio.h>
#include <stdlib.h>
#include "board.h"

/*--------------------------------------------*/
/* INITIALISATION DES CONSTANTES ET VARIABLES */
/*--------------------------------------------*/

#define vert "\033[32m" //
#define blue "\033[34m" // couleurs utilisees
#define reset "\033[0m" //

const char* colors[2] = {vert, blue};   //couleurs differenciants les joueurs

/*---------------------------*/
/* DECLARATION DES FONCTIONS */
/*---------------------------*/

void enter_name(char* names[2]){
    /*
    Entree : names (char**) : Tableau des noms de joueurs

    Demande aux joueurs de renseigner leur nom
    */

    names[0] = malloc(256*sizeof(char));    // Initialise les
    names[1] = malloc(256*sizeof(char));    // chaines de caracteres

    printf(vert "|| JOUEUR 1 ||\nEntrez votre nom : " reset);
    scanf("%s", names[0]);
    printf("votre nom est ");
    printf(vert "%s\n\n", names[0]);

    printf(blue "|| JOUEUR 2 ||\nEntrez votre nom " reset);
    scanf("%s", names[1]);
    printf("votre nom est ");
    printf(blue "%s\n\n", names[1]);
}

void afficher(board game){
    /*
    Entree : game (board) : Gestionnaire de jeu

    Affiche le plateau du jeu avec des decorations et des representations de pieces differenciees
    */
    
    printf("+-----------------------+\n|           N           |\n| /   /   /   \\   \\   \\ |\n");

    for (int i = 0; i < DIMENSION; i++){
        printf("| "); 

        for (int j = 0; j < DIMENSION; j++){
            size s = get_piece_size(game, i, j);    // Recupere la piece de la case cible, ou NONE s'il n'y en a pas

            if (i == picked_piece_line(game) && j == picked_piece_column(game)){    //
                if (j < DIMENSION -1){                                              //
                    printf("â€¢ - ");                                               // Lorsque la case est la position
                } else {                                                            // "theorique" d'une piece selectionnee
                    printf("â€¢ ");                                                 //
                }                                                                   //
            } else if (s == 0){         //  
                if (j < DIMENSION -1){  //
                    printf("+ - ");     // Lorsque la
                } else {                // case est vide
                    printf("+ ");       //
                }                       //
            } else {                        //
                if (j < DIMENSION -1){      //
                    printf("%d - ", s);     // Lorsque la case
                } else {                    // contient une piece
                    printf("%d ", s);       //
                }                           //
            }
        }

        printf("|\n");
        if (i < DIMENSION - 1) printf("| |   |   |   |   |   | |\n");   // Empeche un decalage visuel
    }

    printf("| \\   \\   \\   /   /   / |\n|           S           |\n+-----------------------+\n\n");
}

void initialise(board game, char* names[2]){
    /*
    Entree : game  (board)  : Gestionnaire de jeu
             names (char**) : Tableau des noms de joueurs

    Initialise la partie en demandant aux joueurs de poser une piece de leur cote et chacun leur tour
    */
    
    player current_player = SOUTH_P;    // Joueur qui commence

    printf(reset "Initialisation du plateau\n\n");

    while (is_setup_phase()){   // Tant qu'il y a des pieces Ã  placer
        printf("C'est Ã  %s%s" reset" de placer une piece\n",colors[current_player -1], names[current_player -1]);

        int size = 0;
        printf("Entrez la taille de la piece Ã  placer (entre 1 et 3) : ");
        while (size < 1 || size > 3){   // Controle la saisie du joueur et le fait recommencer en cas d'erreur
            scanf("%d", &size);
            if (size < 1 || size > 3){
                printf("ERREUR : veuillez entrer un nombre entre 1 et 3 :");
            } else if (nb_pieces_available(game, size, current_player) == 0){
                printf("ERREUR : vous n'avez plus de piece de cette taille\nVeuillez entrer une taille de piece disponible : ");
            }
            while (getchar() != '\n');  // Vide la saisie
        }
        
        int column = -1;
        printf("Entrez la colonne de la piece Ã  placer (entre 1 et 6) : ");
        while (column < 1 || column > 6){   // Controle la saisie du joueur et le fait recommencer en cas d'erreur
            scanf("%d", &column);
            if (column < 1 || column > 6){
                printf("ERREUR : veuillez entrer un nombre entre 1 et 6 :");
            } else if (place_piece(game, size, current_player, column-1) == EMPTY){
                printf("ERREUR : la colonne %d n'est pas vide\nVeuillez entrer une colonne vide : ", column);
                column = -1;
            }
            while (getchar() != '\n');  // Vide la saisie
        }
        
        printf("\n");
        
        afficher(game);
        current_player = next_player(current_player);   // Passe au joueur suivant
    }

    printf("Placement des pieces est termine\n\n");
}

void recup_piece(board game, player current_player){
    /*
    Entree : game           (board)  : Gestionnaire de jeu
             current_player (player) : Joueur devant prendre une piece

    Selectionne la piece choisie sur la ligne de pieces la plus proche du camp du joueur et sur la colonne que le joueur saisie
    */
    
    int column = -1;

    printf("Choisissez une colonne parmis la/les piece(s) la/les plus proche(s) de votre camp : ");

    while (column < 1 || column > 6){   // Controle la saisie du joueur et le fait recommencer en cas d'erreur
        scanf("%d", &column);
        if (column < 1 || column > 6){
            printf("ERREUR : veuillez entrer un nombre entre 1 et 6 :");
        } else if (pick_piece(game, current_player, starting_line(current_player, game), column-1) == EMPTY){
            printf("ERREUR : la colonne %d est vide\nVeuillez entrer une colonne non vide : ", column);
            column = -1;
        }
        while (getchar() != '\n');  // Vide la saisie
    }

    printf("\n");
}

void choice_move(board game, player current_player){
    /*
    Entree : game           (board)  : Gestionnaire de jeu
             current_player (player) : Joueur devant prendre une piece

    Deplace la piece selectionnee selon l'emplacement saisie par le joueur, ou realise une des actions autres
    */
    
    char c = ' ';

    printf("Choisissez une direction de deplacement (N, S, E, O");
    if (is_move_possible(game, GOAL)) printf(" ou G pour gagner");
    printf(") ");
    if (movement_left(game) == 0) printf("\nVous pouvez aussi rebondir sur la piece en dessous (choisir une nouvelle direction) ou utiliser le coup special (Z) ");
    if (movement_left(game) < picked_piece_size(game)) printf("\nVous pouvez aussi annuler votre dernier deplacement (D) ou votre mouvement entier (R) ");
    printf(": ");

    while (!(c == 'N' || c == 'S' || c == 'E' || c == 'O') &&                           //
           !(c == 'G' && is_move_possible(game, GOAL)) &&                               // Controle la saisie du joueur et le
           !(c == 'Z'&& movement_left(game) == 0) &&                                    // fait recommencer en cas d'erreur
           !((c == 'D' || c == 'R') && movement_left(game) < picked_piece_size(game))){ //

        scanf("%c", &c);

        while (getchar() != '\n');  // Vide la saisie
        
        if (c == 'N' && is_move_possible(game, NORTH)) move_piece(game, NORTH);         //
        else if (c == 'S' && is_move_possible(game, SOUTH)) move_piece(game, SOUTH);    //
        else if (c == 'E' && is_move_possible(game, EAST)) move_piece(game, EAST);      // Gere les deplacements et le cas du GOAL
        else if (c == 'O' && is_move_possible(game, WEST)) move_piece(game, WEST);      //
        else if (c == 'G' && is_move_possible(game, GOAL)) move_piece(game, GOAL);      //
        else if (c == 'Z' && movement_left(game) == 0){ //
            NULL;                                       // Temporise la phase d'echange sans declancher d'erreur
        }                                               //
        else if (c == 'D' && movement_left(game) < picked_piece_size(game)){
            cancel_step(game);                      //
            if (!is_current_piece(game)){           //
                printf("\n");                       // Annule le dernier mouvement du joueur
                afficher(game);                     // et redeclenche la selection de
                recup_piece(game, current_player);  // piece en cas d'annulation complete
                break;                              //
            }                                       //
        }
        else if (c == 'R' && movement_left(game) < picked_piece_size(game)){
            cancel_movement(game);              //
            printf("\n");                       //
            afficher(game);                     // Annule le mouvement entier et redeclenche la selection de piece
            recup_piece(game, current_player);  //
            break;                              //
        }
        else {
            printf("ERREUR : veuillez entrer une direction valide");
        }

        int line = -1, column = -1;
        while ((c == 'Z' && movement_left(game) == 0) &&            // Controle la saisie du joueur et le
               (line < 1 || line > 6 || column < 1 || column > 6)){ // fait recommencer en cas d'erreur
            printf("Choisissez la nouvelle ligne de la piece en dessous (entre 1 et 6) : ");
            scanf("%d", &line);

            printf("Choisissez la nouvelle colonne de la piece en dessous (entre 1 et 6) : ");
            scanf("%d", &column);

            if (line < 0 || line >= DIMENSION || column < 0 || column >= DIMENSION){
                printf("ERREUR : coordonnees invalides, veuillez reessayer\n");
                line = -1;
                column = -1;
            } else if (swap_piece(game, line -1, column -1) != OK){
                printf("ERREUR : emplacement invalide, veuillez reessayer");
                line = -1;
                column = -1;
            }

            while (getchar() != '\n');  // Vide la saisie
        }

        printf("\n");
        afficher(game);

        if (movement_left(game) == -1){ // Securite permettant le GOAL
            printf("\n");
            break;
        }
    }

    printf("\n");
}

void main_proces(board game, char* names[2]){
    /*
    Entree : game  (board)  : Gestionnaire de jeu
             names (char**) : Tableau des noms de joueurs

    Procede la partie principale du jeu
    */
    
    player current_player = SOUTH_P;    // Joueur qui commence

    printf("Debut de la partie\n\n");

    while (get_winner(game) == NO_PLAYER){  // Tant qu'il n'y a pas de gagnant
        printf("Au tour de %s%s" reset "\n", colors[current_player -1], names[current_player -1]);

        recup_piece(game, current_player);  // Selectionne une piece

        afficher(game);

        while (movement_left(game) != -1) choice_move(game, current_player);    // Deplace la piece selectionnee tant qu'il lui reste des deplacements

        current_player = next_player(current_player);   // Passe au joueur suivant
    }

    printf("\nPARTIE TERMINEE\n\n");
    printf("Vainqueur : %s%s" reset "\n", colors[get_winner(game) -1], names[get_winner(game) -1]);
}

/*---------------------*/
/* PROCESSUS PRINCIPAL */
/*---------------------*/

int main(){
    char* names[2];
    board game = new_game();

    enter_name(names);
    initialise(game, names);
    main_proces(game, names);

    return 0;
}