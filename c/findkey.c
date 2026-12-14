#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "biblio.h"

int main(int argc,char *argv[]){
    if(argc != 3)
    {
        fprintf(stderr,"Erreur mauvais nombre d'argument \n");
        return 1;
    }
    
    char cle [1024];
    int len_cle;

    char *fichierclair = argv[1];
    char *fichierchiffre = argv[2];
    
    if (findkey_file(fichierclair, fichierchiffre, cle, &len_cle)!= 0){
        return 1;
    }

    fprintf(stderr, "%d\n", len_cle);
    fwrite(cle,1,len_cle,stdout);
    
    return 0;
}
