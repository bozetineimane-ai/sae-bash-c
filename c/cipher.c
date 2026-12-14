#include<stdio.h>
#include <stdlib.h>
#include <string.h>


int main(int argc,char *argv[])
{
    if(argc!=3)
    {
        printf("Error mauvais nombre d'argument \n");
        return 1;
    }


    char *key = argv[1];
    char *filename = argv[2];
    int key_len = strlen(key);


    if(key_len<=0){
      printf ("erreur clé non valide");
      return 1;
    }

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

   const char *B64="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
   int key_index;
   int i;
   int c_index;
   int k = 0;

    for(i=0;i<size;i++)
    {
	    char c= buffer [i];
        if (!strchr(B64, c)){
            continue; //pour ne par chifferer
        }
             
        if(c == '=')
            {continue ;}
        else if( c=='/') 
            { c_index=63; }
        else if(  c>='0' && c <='9') 
            {c_index=c-'0'+52; }
        else if( c>='a' && c <= 'z')
            {c_index=c-'a'+26; }
        else if( c>='A' && c <= 'Z')
            {c_index=c-'A'; }
        else if( c=='+') 
            { c_index=62;}
		//indice de la clé 
		char kc = key[k%key_len];
		if(kc == '/')
			{key_index = 63;}
		else if(  kc>='0' && kc <='9') 
            { key_index=kc-'0'+52; }
        else if( kc>='a' && kc <= 'z')
            {key_index=kc-'a'+26; }
        else if( kc>='A' && kc <= 'Z')
            {key_index=kc-'A'; }
        else if( kc=='+') 
            {key_index=62;}
		int new_index = (key_index + c_index) % 64;
		char new_char = B64[new_index];
		buffer[i] = new_char;
		
		k++;
    }
    fclose (f);

    f=fopen(filename,"wb");
    if(f==NULL)
    {
       printf("Error \n");
       return 1;
    }
    size_t  m=fwrite(buffer,1,size,f);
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