#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

Status_e fun1(char *cp)                                                                     // validation for .bmp file
{
    char *cptr=NULL;

    if((cptr = strstr(cp,".bmp"))==NULL)                                                // check .bmp is in file name or not
    {
        printf("File is not having .bmp extention, so this file is not bmp file\n");
        return e_failure;
    }

    if ((strcmp(cptr, ".bmp"))!=0)                                            // check only .bmp is there or not 
    {
        printf("Source image file is not a .bmp file ( please check third argument )\n");
        return e_failure;
    }

    
    return e_success;

}


Status_e fun2(char *cp)                                                                     // validation for text file
{
    
    char *cptr=NULL;

    if((cptr = strstr(cp,".txt"))==NULL)                                                // check .txt is in file name or not
    {
        printf("File is not having .txt extention, so this file is not txt file\n");
        return e_failure;
    }

    if ((strcmp(cptr, ".txt"))!=0)                                            // check only .txt is there or not 
    {
        printf("Secret file is not a .txt file ( please check Fourth argument )\n");
        return e_failure;
    }

    
    return e_success;
}


Status_e fun3(char *cp)                                                                     // validation for .bmp file
{
    char *cptr=NULL;

    if((cptr = strstr(cp,".bmp"))==NULL)                                                // check .bmp is in file name or not
    {
        printf("File is not having .bmp extention, so this file is not bmp file\n");
        return e_failure;
    }

    if ((strcmp(cptr, ".bmp"))!=0)                                            // check only .bmp is there or not 
    {
        printf("Destination image file is not a .bmp file ( please check Fifth argument )\n");
        return e_failure;
    }

    
    return e_success;

}

// decoding validTIONS

Status_d f1(char *cp)                                                                     // validation for .bmp file
{
    char *cptr=NULL;

    if((cptr = strstr(cp,".bmp"))==NULL)                                                // check .bmp is in file name or not
    {
        printf("File is not having .bmp extention, so this file is not bmp file\n");
        return d_failure;
    }

    if ((strcmp(cptr, ".bmp"))!=0)                                            // check only .bmp is there or not 
    {
        printf("Destination image file is not a .bmp file ( please check third argument )\n");
        return d_failure;
    }

    
    return d_success;

}


char* f2(char *cp)
{
    char *cptr=NULL;

    if((strstr(cp,"."))!=NULL)
    {
        return strtok(cp,".");                                                                  // removed extension of given file name
    }

    return cp;                                                                                  // given optional name of secret file
  
}