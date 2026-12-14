#ifndef BIBLIO_H
#define BIBLIO_H

void decipher_buffer(unsigned char *buffer, long size, const char *key, int key_len);
int decipher_file(const char *filename,const char *key);

int findkey_buffer(const unsigned char *bufferc, const unsigned char *bufferf, long size, char *cle, int *len_cle );
int findkey_file (const char *fichierclair, const char *fichierchiffre, char *cle, int *len_cle);
    
#endif