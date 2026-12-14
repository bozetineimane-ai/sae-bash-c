#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include "biblio.h"


void decipher_buffer(unsigned char *buffer,long size,const char *key,int key_len){
   const char *B64="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
   int key_index;
   int new_index;
   int k = 0;
   long i;
    for(i=0;i<size;i++)
    {
        char c= buffer [i];
        if (!strchr(B64, c))
            {continue;}
        if(c == '=')
            { continue ;}
        else if( c=='/')
            { new_index=63; }
        else if( c>='0' && c <='9')
            { new_index=c-'0'+52; }
        else if( c>='a' && c <= 'z')
            { new_index=c-'a'+26; }
        else if( c>='A' && c <= 'Z')
            { new_index=c-'A'; }
        else if( c=='+')
            { new_index=62;}

        //indice de la clé

        char kc = key[k%key_len];
        if(kc == '/')
            {key_index = 63;}
        else if( kc>='0' && kc <='9')
            {key_index=kc-'0'+52; }
        else if( kc>='a' && kc <= 'z')
            {key_index=kc-'a'+26; }
        else if( kc>='A' && kc <= 'Z')
            { key_index=kc-'A'; }
        else if( kc=='+')
            { key_index=62;}


        int c_index = (new_index - key_index+64) % 64;
        char new_char = B64[c_index];
        buffer[i]= new_char;
         

        k++;
    }
    
}


int decipher_file(const char *filename,const char *key){

    
    long size;

    FILE *f=fopen(filename,"rb");
    if(f==NULL)
    {
       printf("Error \n");
       return 1;
    }
    fseek(f, 0, SEEK_END);//apres ca le curseur est a la fin du fichier
    size=ftell(f);
    fseek(f, 0, SEEK_SET);//repositionner le curseur au debut du fichier pour pouvoir lire sinon on recupere rien


    unsigned char *buffer=malloc(size+1);
    if(buffer==NULL)
    {
        printf("Error\n");
        fclose (f);
        return 1;
    }


   size_t n=fread(buffer,1,size,f);
   if(n != size )
   {
    printf("erreur de lecture du fichier \n");
    free(buffer);
    fclose(f);
    return 1 ;
   }
   fclose(f);

   

   decipher_buffer(buffer,size,key,strlen(key));

   f=fopen(filename,"wb");
    if(f==NULL)
    {
       printf("Error \n");
       return 1;
    }
    size_t m=fwrite(buffer,1,size,f);
    if(m != size){
        printf ("erreur d'ecriture\n");
        fclose(f); 
        free(buffer);
        return 1;
    }
   
    fclose(f);
    free(buffer);
    return 0;
}

int findkey_buffer(const unsigned char *bufferc ,const unsigned char *bufferf,long size ,char *cle ,int *len_cle ){
    int i;
    const char *B64="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

    int *key_index = malloc(size * sizeof(int) );
    if (key_index == NULL){
        fprintf(stderr, "erreur d'allocation de key_index\n");
        return 1;
    }
    int k=0;
    for ( i=0; i < size; i++){
        char c_clair = bufferc[i];
        char c_chiffre = bufferf[i];

        if (!strchr(B64, c_clair)) continue;
        if (!strchr(B64, c_chiffre)) continue;

        int ci , fi;

        if( c_clair>='A' && c_clair <= 'Z')
            ci=c_clair-'A'; 
        else if( c_clair>='a' && c_clair <= 'z')
            ci=c_clair-'a'+26; 
        else if( c_clair>='0' && c_clair<='9')
            ci=c_clair-'0'+52;
        else if( c_clair=='+')
            ci=62;
        else if( c_clair=='/')
            ci=63;
        else continue;


        //chifréé
        
        if( c_chiffre>='A' && c_chiffre <= 'Z')
            fi=c_chiffre-'A';
        else if( c_chiffre>='a' && c_chiffre <= 'z')
            fi=c_chiffre-'a'+26;
        else if( c_chiffre>='0' && c_chiffre<='9')
            fi=c_chiffre-'0'+52;
        else if( c_chiffre=='+')
            fi=62;
        else if( c_chiffre =='/')
            fi=63;
        else continue;

        key_index[k]=((fi - ci) + 64) % 64;
        k++;
    }
    int len_key = 0;
    int L;
    int valide;
    for (L=1; L<=k; L++){
        valide = 1;
        for (i=0; i<k;i++){
            if (key_index[i]!= key_index[i%L]){
                valide = 0;
                break;
            }
        }
        if (valide == 1) {
            len_key = L;
            break;
        }
    }
    if (len_key == 0){
        fprintf(stderr,"clé non trouvée \n");
        free(key_index);
        return 1;
    }
    // copie de la clé 
    for (i=0; i<len_key;i++){
        cle[i]=B64[key_index[i]];
    }
    cle[len_key]='\0';
    *len_cle = len_key;
    free(key_index);
    return 0;

}



int findkey_file (const char *fichierclair, const char *fichierchiffre, char *cle ,int *len_cle){
    
    FILE *fc=fopen(fichierclair,"rb");
        if(fc == NULL)
        {
            fprintf(stderr,"Erreur de lecture du fichier clair \n");
            return 1;
        }
    FILE *ff = fopen(fichierchiffre,"rb");
        if(ff == NULL)
        {
            fprintf(stderr,"Erreur de lecture du fichier chiffré  \n");
            return 1;
        }

    fseek(fc, 0, SEEK_END);
    long len_fc = ftell(fc);
    fseek(fc, 0, SEEK_SET);

    fseek(ff, 0, SEEK_END);
    long len_ff=ftell(ff);
    fseek(ff, 0, SEEK_SET);

    if (len_ff != len_fc){
        fprintf(stderr,"erreur; la taille des deux fichiers ne sont pas égaux");
        fclose(fc);
        fclose(ff);
        return 1;
    }

    unsigned char *bufferc = malloc(len_fc);
    if(bufferc == NULL)
    {
        fprintf(stderr,"allocation échoué \n");
        fclose(fc);
        fclose(ff);
        return 1;
    }

    unsigned char *bufferf = malloc(len_ff);
    if(bufferf == NULL)
    {
        fprintf(stderr,"allocation échoué  \n");
        free(bufferc);
        fclose(ff);
        fclose(fc);
        return 1;
    }

    size_t n = fread(bufferc,1,len_fc,fc);
    if(n != len_fc )
    {
        fprintf(stderr,"erreur de lecture du fichier clair \n");
        free(bufferc);
        fclose(fc);
        free(bufferf);
        fclose(ff);
        return 1 ;
    }
    size_t m = fread(bufferf,1,len_ff,ff);
    if(m != len_ff )
    {
        fprintf(stderr,"erreur de lecture du fichier chiffré \n");
        free(bufferf);
        fclose(ff);
        free(bufferc);
        fclose(fc);
        return 1 ;
    }
    fclose(fc);
    fclose(ff);

    int r = findkey_buffer(bufferc, bufferf, len_fc, cle, len_cle);
    
    free(bufferc);
    free(bufferf);
    

    return r;
}