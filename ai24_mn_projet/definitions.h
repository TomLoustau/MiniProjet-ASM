/*  Atelier Photo - Travaux Pratiques UV MI01
 Copyright (C) 2019 S. Bonnet, Université de Technologie de Compiègne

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
#ifndef __DEFINITIONS_H__
#define __DEFINITIONS_H__

struct game_elements	{
	    uint32_t flag_start;	// Drapeau pour indiquer si le jeu a commencé ou non
	    uint32_t flag_stop;		// Drapeau pour indiquer si le jeu doit s'arrêter ou non
	    uint32_t x;				// Position en x du coin de la balle
	    uint32_t y;				// Position en y du coin de la balle
	    int32_t var_x;			// Vitesse en x du coin de la balle
	    int32_t var_y;			// Vitesse en y du coin de la balle
	    uint32_t color;			// Coleur du balle
	    uint32_t bounce;		// Compteur du nombre total de sauts
	    uint32_t score_j1;		// Score du premier joueur
	    uint32_t score_j2;		// Score du deuxième joueur
	} ;

#endif
