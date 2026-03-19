#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>

#include "types.h"

typedef struct _DecodeInfo
{
    /* Secret File Info */
    char secret_fname[50];                          // To store the secret file name                                            Done
    FILE *fptr_secret;                              // To store the secret file address                                         DONE
    char extn_secret_file[5];                       // To store the Secret file extension                                       DONE
    long size_secret_file;                          // To store the size of the secret data                                     DONE
    long size_secret_file_extn;                     // secret file extension size                                               DONE

    /* Stego Image Info */
    char *dest_image_fname;                         // To store the dest file name
    FILE *fptr_dest_image;                          // To store the address of stego image


    char *MS_D;                                     // to store decoded magic string

} DecodeInfo;

/* Encoding function prototype */

/* Read and validate Decode args from argv */
Status_d read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status_d do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status_d open_files_d(DecodeInfo *decInfo);

/* decode Magic String */
Status_d MAGIC_STRING_d(DecodeInfo *decInfo);

/* decode secret file extn size */
Status_d decode_secret_file_extn_size(DecodeInfo *decInfo);

/* decode secret file extn  */
Status_d decode_secret_file_extn(DecodeInfo *decInfo);

/* decode secret file size */
Status_d decode_secret_file_size(DecodeInfo *decInfo);

/* Open secret file */
Status_d open_secret_file(DecodeInfo *decInfo);

/* decode secret file data */
Status_d decode_secret_file_data(DecodeInfo *decInfo);






/* Decode a byte from LSB of dest image data in array */                    // decode character (1 byte) from dest file
Status_d decode_byte_from_lsb(char *image_buffer, char *cptr);

/* Decode a size from LSB of dest image data in array */                    // decode size (4 byte) from dest file  ( from 32 bytes take 32 bits from lsb of dest file)
Status_d decode_size_from_lsb(char *image_buffer, int *ptr);










// validation is it file 
Status_d f1(char *);                                  // dest file vld
char* f2(char *);                                   // optional secret file

#endif