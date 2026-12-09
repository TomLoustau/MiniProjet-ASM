/*  vintage game - Travaux Pratiques UV AI24
 Copyright (C) 2019 S. Bonnet, J. Carino, Université de Technologie de Compiègne

 This program is free software; you can redistribute it and/or
 modify it under the terms of the GNU General Public License
 as published by the Free Software Foundation; either version 2
 of the License, or (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
*/

#include <stdlib.h>
#include <stdint.h>

#include "definitions.h"
#include "utils.h"

#define TAILLEBALLE   (30) //30

//Fonction utilisée pour afficher la balle
void plot_balle(uint32_t x, uint32_t y, uint32_t img_width, uint8_t *img_src, uint32_t color){
	uint32_t* ptr;

	for (int i = 0; i < TAILLEBALLE ; i++)
		for (int j = 0; j < TAILLEBALLE ; j++ ){
			ptr = ((uint32_t*)img_src + (y + i)*img_width + (x + j));
			*ptr = color;
	}


}

// Fonction utilisée pour imprimer le score de chaque joueur à l'aide d'une image sprite
void plot_num(uint32_t x, uint32_t y, uint32_t img_width, uint8_t num, uint8_t *img_src, uint8_t *img_dst, uint32_t color){
	uint32_t *ptr_src, *ptr_dst, col = 0;

	if (color == 1)
		col = 112;

	for (int i = 0; i < 112 ; i++)
		for (int j = 0; j < 80 ; j++ ){
			ptr_dst = ((uint32_t*)img_dst + (y + i)*img_width + (x + j));
			ptr_src = ((uint32_t*)img_src + (i + col)*800 + j + num*80);
			*ptr_dst = *ptr_src;
	}


}

// Fonction pour tracer la ligne au milieu
void plot_line(uint32_t img_width, int32_t img_height, uint8_t *img_dst, uint32_t color ){
	uint32_t *ptr_dst;


	for (int i = 0; i < img_height ; i++)
		for (int j = -3; j <= 3 ; j++ ){
				ptr_dst = ((uint32_t*)img_dst + (i)*img_width + (img_width/2 + j));
				*ptr_dst = color;
	}


}

/* process_image_c
 *
 * Implémentation en C de l'algorithme de traitement
 *
 */
void process_game1_c(uint32_t img_width, uint32_t img_height,
        uint8_t *img_src, uint8_t *img_num, void *Data)
{

	// Créer l'interface pour les données du jeu
	struct game_elements *elements_ptr;

	// Convertit l'espace mémoire dédié aux données du jeu dans l'interface pour accéder et manipuler les variables
	elements_ptr = (struct game_elements *) Data;

	if (elements_ptr->flag_start == 0) {		// Vérifiez si le jeu a commencé ou non
		elements_ptr->flag_start = 1;			// Commence le jeu
		elements_ptr->flag_stop = 0;			// Le jeu n'est pas marqué pour s'arrêter
		elements_ptr->x = 1;					// position en x du coin de la balle
		elements_ptr->y = 5;					// position en y du coin de la balle
		elements_ptr->var_x = 1;				// vitesse en x du coin de la balle
		elements_ptr->var_y = 1;				// vitesse en y du coin de la balle
		elements_ptr->color = 0xFF0F0F0F;		// Coleur du balle
		elements_ptr->bounce = 0;				// Compteur du nombre total de sauts
		elements_ptr->score_j1 = 0;				// Score du premier joueur
		elements_ptr->score_j2 = 0;				// Score du deuxième joueur

	} else {
		// attente pour fluidiser le déplacement
		for (uint64_t j = 0; j < 1000000; ++j);

		// conserver la balle dans la fenetre graphique
		if (elements_ptr->x >= img_width-TAILLEBALLE){
			elements_ptr->var_x = -1;									// Changer la direction de la balle
			elements_ptr->color = leftRotate(elements_ptr->color, 3);	// Changer la couleur de la boule
			elements_ptr->bounce ++;									// Augmenter le nombre de rebonds totaux
			elements_ptr->score_j1 ++;									// Augmente le score du premier joueur
		}else if (elements_ptr->x <= 0) {
			elements_ptr->var_x = 1;									// Changer la direction de la balle
			elements_ptr->color = leftRotate(elements_ptr->color, 3);	// Changer la couleur de la boule
			elements_ptr->bounce ++;									// Augmenter le nombre de rebonds totaux
			elements_ptr->score_j2 ++;									// Augmente le score du premier joueur
		}
		if (elements_ptr->y >= img_height-TAILLEBALLE-5){
			elements_ptr->var_y = -1;									// Changer la direction de la balle
			elements_ptr->color = leftRotate(elements_ptr->color, 3);	// Changer la couleur de la boule
			elements_ptr->bounce ++;									// Augmenter le nombre de rebonds totaux
		}else if (elements_ptr->y <= 5) {
			elements_ptr->var_y = 1;									// Changer la direction de la balle
			elements_ptr->color = leftRotate(elements_ptr->color, 3);	// Changer la couleur de la boule
			elements_ptr->bounce ++;									// Augmenter le nombre de rebonds totaux
		}

		// Effacer l'écran
		plot_balle(elements_ptr->x, elements_ptr->y, img_width, img_src, 0XFF000000);

		// décaler les éléments
		elements_ptr->x = elements_ptr->x + elements_ptr->var_x;
		elements_ptr->y = elements_ptr->y + elements_ptr->var_y;

		// on trace les éléments
		plot_line(img_width, img_height, img_src, 0xffffffff );
		plot_num(270, 35, img_width, elements_ptr->score_j1, img_num, img_src, 1);
		plot_num(450, 35, img_width, elements_ptr->score_j2, img_num, img_src, 0);
		plot_balle(elements_ptr->x, elements_ptr->y, img_width, img_src, elements_ptr->color | 0XFF000000);


		if (elements_ptr->bounce >= 20){
			elements_ptr->flag_stop = 1;
			// Effacer l'écran
			plot_balle(elements_ptr->x, elements_ptr->y, img_width, img_src, 0XFF000000);
		}

	}



}


