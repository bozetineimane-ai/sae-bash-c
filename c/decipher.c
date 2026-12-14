#include<stdio.h>
#include <stdlib.h>
#include "biblio.h"


int main(int argc,char *argv[])
{
    if(argc!=3)
    {
        printf("Error mauvais nombre d'argument \n");
        return 1;
    }


    char *key = argv[1];
    char *filename = argv[2];

    if(decipher_file(filename,key)!=0){
      printf ("erreur clé non valide");
      return 1;
    }

   return 0; 
}