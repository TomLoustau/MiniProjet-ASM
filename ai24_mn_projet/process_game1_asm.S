/*  process_game1_asm.S
 
    AI24 - Mini projet Vintage Game
*/

.file "process_game1_asm.S"
.intel_syntax noprefix

.text

/***********************************************************************
  Sous-programme process_game1_asm
    
  Réalise le traitement d'une image 32 bits.
  
  Le passage des paramètres respecte les conventions x64 sous Linux
  
  Par registres :
            Largeur de l'image : rdi
            Hauteur de l'image : rsi
            Pointeur sur l'image source : rdx
            Pointeur sur l'image nombres : rcx
            Pointeur sur la zone de données : r8

  
  Les registes rbx, rbp, r12, r13, r14, et r15 doivent être sauvegardés
  si vous les utilisez (sauvegarde par l'appelé). Les autres registres 
  peuvent être modifiés sans risque (sauvegardés par l'appelant).
***********************************************************************/

.global process_game1_asm
process_game1_asm:
            push    rbp
            mov     rbp, rsp
            push    rbx
            push    r12
            push    r13
            push    r14
            push	r15

            /***********************************************************
              Ajoutez votre code ici
             **********************************************************/



			mov   dword ptr [r8 + 4], 0x1		/* Le bucle est fini quand elements_ptr->flag_stop = 1 */
			pop   r15
			pop   r14
			pop   r13
			pop   r12
			pop   rbx
			pop   rbp
            ret









