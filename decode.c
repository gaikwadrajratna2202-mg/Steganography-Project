#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"


Status_d read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)                         // ---> DONE
{
    if(!(argc>=3))                                                                
    {
        printf("Number of argument should be greater than or equal to 3\n");
        return 0;
    }

    if((f1(argv[2]))==d_success)                                                              // check destination.bmp file is valid file or not
    {
        decInfo->dest_image_fname = argv[2];                                                  // storing destination file name
    }
    else
    {
        return d_failure;
    }

    if(argv[3]==NULL)                                                                               // if user not give optional secret text file, then take by default file name without extension
    {
        strcpy(decInfo->secret_fname, "Default"); 
    }
    else
    {
        strcpy(decInfo->secret_fname, f2(argv[3]));                                                        // removing extention and storing secret file name
        
    }
    
    return d_success;
}


Status_d open_files_d(DecodeInfo *decInfo)
{
    // Stego Image file             or  destinasion (Default) image file
    decInfo->fptr_dest_image = fopen(decInfo->dest_image_fname, "r");                           // Opening destination file
    // Do Error handling
    if (decInfo->fptr_dest_image == NULL)                                                       // Error handling
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->dest_image_fname);

        return d_failure;
    }

    fseek(decInfo->fptr_dest_image,54,SEEK_SET);                                                 // skip 54 bytes of dest file from starting

    //printf("pointing ---> %ld\n",ftell(decInfo->fptr_dest_image));

    // No failure return d_success
    return d_success;
}


Status_d MAGIC_STRING_d(DecodeInfo *decInfo)                            // DONE                 // after decoding we store in structure member
{
    int i=0;
    char imageBuffer[8], character, decoded_MS[3];    

    for(int i=0; i<2; i++)
    {
        character = 0;

        fread(imageBuffer,8,1,decInfo->fptr_dest_image);                                        // taking 8 bytes from dest file bmp

        decode_byte_from_lsb(imageBuffer, &character);                                          // decoding that 8 bytes (imagebuffer) into 1 byte(structure member)

        decoded_MS[i] = character;
    }
    decoded_MS[2] = '\0';


    if((strcmp(MAGIC_STRING, decoded_MS))!=0)                                                   // comparing decoded magic string with our magic string
    {
        printf("Decoded Magic string is not match with Original magic string\n");
        return d_failure;
    }

    return d_success;
}


Status_d decode_secret_file_extn_size(DecodeInfo *decInfo)              // DONE
{

    int ext_size; 
    char imageBuffer[32], character=0;                                                          // bec size is 4 bytes (int)

    fread(imageBuffer, 32, 1, decInfo->fptr_dest_image);                                        // reading 32 bytes from source bmp file for storing 32 bits (size of extension)

    decode_size_from_lsb(imageBuffer, &ext_size);                                               // encoding size at lsb of each byte of source and new data store in imagebuffer


    decInfo->size_secret_file_extn = ext_size;                                                  // extension size store in structure
    return d_success;

}


Status_d decode_secret_file_extn(DecodeInfo *decInfo)                                                 
{
    int i=0;
    char imageBuffer[8], ext_file[10];
    char character=0;                                                                           

    for(i=0; i<decInfo->size_secret_file_extn; i++)                                             // loop run extension size times of secret file
    {
        fread(imageBuffer, 8, 1, decInfo->fptr_dest_image);                                     // reading 8 bytes from destination file and store into the imageBuffer

        decode_byte_from_lsb( imageBuffer, &character );                                        // decode 1 character from destination file and store in character

        ext_file[i]=character;                                                                  // storing characters ( extn of secret file) one by one in character array
        
    }

    ext_file[i] = '\0';                                                                         // adding null at end of character array = string

    strcpy(decInfo->extn_secret_file, ext_file);                                                // extension of secret file store in stucture

    strcat(decInfo->secret_fname, decInfo->extn_secret_file);                                   // Concaginate secter file name and its extension


    //printf("Sec FN --> %s\n",decInfo->secret_fname);
    //printf("Ext --> %s\n",decInfo->extn_secret_file);                                     NOTE : string function only work for strings not for character pointer, because it doesnt having null at end


    return d_success;
}



Status_d decode_secret_file_size(DecodeInfo *decInfo)
{
    char imageBuffer[32];
    int file_size;                                                                              
    
    fread(imageBuffer, 32, 1, decInfo->fptr_dest_image);                                        // size of secret file is 4 bytes so for that we need 32 bytes from destination bmp file

    decode_size_from_lsb(imageBuffer, &file_size);                                              // decode 4 bytes (file size) from 32 bytes (image buffer)

    // no need to write data , its alrady there

    decInfo->size_secret_file = file_size;                                                      // store file size in structure


    return d_success;
}



Status_d open_secret_file(DecodeInfo *decInfo)                                                  // Error : when file open , name from structure is changed of file  ---> its happen due to i use character pointer except of character array
{
    
    // for write no need to ckeck file open or not (only for read mode)

    decInfo->fptr_secret = fopen(decInfo->secret_fname,"w");                                    // open secret file


    if (decInfo->fptr_secret == NULL)                                                           // No need in write, ( check file is open properly or not)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secret_fname);

        return d_failure;
    }

    return d_success;

}



Status_d decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8], character;

    for(int i=0; i<decInfo->size_secret_file; i++)                                              // loop run upto secret file size time
    {
        fread(image_buffer, 8, 1, decInfo->fptr_dest_image);                                    // reading 8 bytes from dest file

        decode_byte_from_lsb(image_buffer, &character);                                         // decoding 1 byte from that 8 bytes and store in character

        fwrite(&character, 1, 1, decInfo->fptr_secret);                                         // storing that character (1 byte) in secret file
    }


    return d_success;
}






Status_d decode_byte_from_lsb(char *image_buffer, char *cptr)              // DONE              (IMP revise it)                          // it take 8 bytes (image_buffer) and get lsb from each byte and give one byte(data)
{
    int temp, j=7;
    int byte[8];
    for(int i=0; i<8; i++)                                                                      // we have to collect 8 bits from each byte of lsb 
    {
        if(image_buffer[i] & (1))                                                               // check lsb is 1 or 0 of one byte
        {
            temp=1;
        }
        else
        {
            temp=0;
        }  
        
        byte[j] = temp;                                                                         // storing in reverse order ( bec. we are collecting from msb not lsb (at encoding time we store from lsb))
        j--;
        

    }

    
    for(int i=0; i<8; i++)                                                                      // making 8 bits to one character by lefft shifting the bits
    {
        *cptr = (*cptr<<1) | byte[i];                                                           // Logic to form 1 byte( character) from 8 bytes
        
    }    

    return d_success;
}    



Status_d decode_size_from_lsb(char *image_buffer, int *ptr)                                     // IMP (revise it)
{
    int temp, j=31;
    int byte[32];
    for(int i=0; i<32; i++)                                                                     // we have 8 bits to store
    {
        if(image_buffer[i] & (1))                                                               // check lsb is 1 or 0 of one byte
        {
            temp=1;
        }
        else
        {
            temp=0;
        }  
        
        byte[j] = temp;                                                                         // storing in reverse order ( bec. we are collecting from msb not lsb (at encoding time we store from lsb))
        j--;
        

    }

    
    for(int i=0; i<32; i++)                                                                     // making 8 bits to one character
    {
        *ptr = (*ptr<<1) | byte[i];                                                             // LOGIC
        
    }
    

    return d_success;
}


Status_d do_decoding(DecodeInfo *decInfo)
{

    if((open_files_d(decInfo))!=d_success)                                                      // open destination bmp file
    {
        return d_failure;
    }
    printf("Destinasion File open successfully\n");

                                                                             
    if((MAGIC_STRING_d(decInfo))!=d_success)                                                    // Decoding magic string                ( And conpare with our magic string)
    {
        printf("Magic string is not decoded properly\n");
        return d_failure;
    }
    printf("Decoded magic string successfully\n");


    if((decode_secret_file_extn_size(decInfo))!=d_success)                                      // Decoding secret file extension size      ( store in structure)         
    {
        printf("Secret file extension size is not decoded properly\n");
        return d_failure;
    }
    printf("Decoded Secret file extension size successfully\n");


    if((decode_secret_file_extn(decInfo))!=d_success)                                           // Decoding secret file extension      ( store in structure)         
    {
        printf("Secret file extension is not decoded properly\n");
        return d_failure;
    }
    printf("Decoded Secret file extension successfully\n");    


    if((decode_secret_file_size(decInfo))!=d_success)                                           // Decoding secret file size    ( store in structure)         
    {
        printf("Secret file size is not decoded properly\n");
        return d_failure;
    }
    printf("Decoded Secret file size successfully\n");


    if((open_secret_file(decInfo))!=d_success)                                                  // Open secret file             
    {
        printf("Secret file is not Opened Succcessfully\n");
        return d_failure;
    }
    printf("Opened Secret file successfully\n");


    if((decode_secret_file_data(decInfo))!=d_success)                                           // Decoding secret file data  ( from dest file and store in secret file) 
    {
        printf("Secret file data is not decoded properly\n");
        return d_failure;
    }
    printf("Decoded Secret file data successfully\n");

    


    // reference

    // printf("secret file name ---> %s\n",decInfo->secret_fname);
    // printf("Extn of secert file ---> %s\n",decInfo->extn_secret_file);
    // printf("size of secret file extn ---> %ld\n",(decInfo->size_secret_file_extn));
    // printf("size of secret file  ---> %ld\n",(decInfo->size_secret_file));

    fclose(decInfo->fptr_dest_image);
    fclose(decInfo->fptr_secret);

    return d_success;

}