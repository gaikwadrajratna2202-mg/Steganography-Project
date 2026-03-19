#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"


/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;                                                                          // pixal size in bytes ( size of all image file except of header(54 bytes) in bytes)
}

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    fseek(fptr,0,SEEK_END);                                                                             // move pointing of pointer at end of file
    long size = ftell(fptr);   
    rewind(fptr);
    return   size;                                                                                      // geting current position index
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status_e read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    if(!(argc>=4))                                                                
    {
        printf("Number of argument should be greater than or equal to 4\n");
        return 0;
    }

    if((fun1(argv[2]))==e_success)                                                                      // check source .bmp file is valid file or not
    {
        encInfo->src_image_fname = argv[2];                                                             // store source bmp file name in structure
        
    }
    else
    {
        return e_failure;
    }

    if((fun2(argv[3]))==e_success)                                                                      // check secret .txt file is valid file or not
    {
        encInfo->secret_fname = argv[3];                                                                // store secret file name in structure

        char *cptr=NULL;

        cptr = strrchr(encInfo->secret_fname, '.');                                                     // get extension of sectear file

        strcpy(encInfo->extn_secret_file, cptr);                                                        // secret file extension store in structure

    }
    else
    {
        return e_failure;
    }

    if(argv[4]==NULL)                                                                                   // if user not give destination text file, then take by default file
    {
        encInfo->dest_image_fname = "Default.bmp";                                                      // store default destination bmp file name in structure
    }
    else
    {
        if((fun3(argv[4]))==e_success)                                                                  // check destination .bmp file is valid file or not
        {
            encInfo->dest_image_fname = argv[4];                                                        // store given destination bmp file name in structure
        }
        else
        {
            return e_failure;
        }
    }
    
    return e_success;
}

Status_e open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }


    // Secret file

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    unsigned int secret_file_size;                                                                      // find size of secret file and store in structure

    fseek(encInfo->fptr_secret,0,SEEK_END);
    secret_file_size = ftell(encInfo->fptr_secret);
    rewind(encInfo->fptr_secret);

    encInfo->size_secret_file = secret_file_size;


    // Stego Image file
    encInfo->fptr_dest_image = fopen(encInfo->dest_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_dest_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->dest_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status_e check_capacity(EncodeInfo *encInfo)
{
    if((get_image_size_for_bmp(encInfo->fptr_src_image)) > ((8*get_file_size(encInfo->fptr_secret))+16+32+32+32))                    // size of pixal in bytes > size of secret file in bytes + some extra data for security and uses like magic string and at time of output we need secert file extension when we decode
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status_e copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);                                                                             // pointing go to start

    char imagebuffer[20];                                                                               // store 1 byte temperary

    for(int i=0; i<54; i++)                                                                             // writing 54 bytes in destination .bmp file from image buffer
    {
        fread(imagebuffer, 1, 1, fptr_src_image);                                                       // reading 54 bytes from source image (.bmp) file
        fwrite(imagebuffer, 1, 1, fptr_dest_image);  
    }


    if(ftell(fptr_dest_image)==54 && ftell(fptr_src_image)==54)                                         // checking offset of both pointer
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }

}
Status_e encode_magic_string(const char *magic_string, EncodeInfo *encInfo)                             // storing magic string (at lsb) in source data and that data pass in destination bmp file
{
    int i=0;
    char imageBuffer[20];

    while(magic_string[i])                                                                              // 2 times
    {
        fread(imageBuffer,8,1,encInfo->fptr_src_image);                                                 // Read 8 bytes from src image store into the imageBuffer

        encode_byte_to_lsb(magic_string[i], imageBuffer);                                               // storing one character of magic string(8 bits) into 8 bytes of source data ( imagebuffer having 8 bytes of source file)

        fwrite(imageBuffer,8,1,encInfo->fptr_dest_image);                                               // write 8 bytes in destination file from image buffer (its updated with secerate data at lsb of each byte )

        i++;
    }
    // printf("source file ---> %ld\n",ftell(encInfo->fptr_src_image));
    // printf("Dest file ---> %ld\n",ftell(encInfo->fptr_dest_image));

    if(ftell(encInfo->fptr_src_image)!=ftell(encInfo->fptr_dest_image))                                 // Check the offset of both pointer
    {
        return e_failure;
    }

    return e_success;

}
Status_e encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    // printf("Size of extn ---> %d\n",size);
    // printf("Size of secert file ---> %ld\n",encInfo->size_secret_file);
    // printf("structure df ---> %s\n",(encInfo->dest_image_fname)); 
    //printf("Secret file extn ---> %s\n",(encInfo->extn_secret_file)); 
    //printf("Secret file name ---> %s\n",(encInfo->secret_fname)); 

    char imageBuffer[32];                                                                               // bec size is 4 bytes (int)

    fread(imageBuffer, 32, 1, encInfo->fptr_src_image);                                                 // reading 32 bytes from source bmp file for storing 32 bits (size of extension)

    encode_size_to_lsb(size, imageBuffer);                                                              // encoding size at lsb of each byte of source and new data store in imagebuffer

    fwrite(imageBuffer, 32, 1, encInfo->fptr_dest_image);                                               // write 32 bytes in destination file from image buffer (its updated with secerate data at lsb of each byte )

    if(ftell(encInfo->fptr_src_image)!=ftell(encInfo->fptr_dest_image))                                 // Check the offset of both pointer
    {
        return e_failure;
    }

    return e_success;

}

Status_e encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int i=0;
    char imageBuffer[20];                                                                               // for taking 8 bytes from source bmp file ( bec. encoding 1 character by character (t char need 8 bytes)) 

    while(encInfo->extn_secret_file[i])                                                                 // loop run extension times of secret file
    {

        fread(imageBuffer, 8, 1, encInfo->fptr_src_image);                                              // reading 8 bytes from source file and store into the imageBuffer

        encode_byte_to_lsb(file_extn[i] , imageBuffer);                                                 // encode 1 character of secret file and store in imageBuffer

        fwrite(imageBuffer, 8, 1, encInfo->fptr_dest_image);

        i++;
    }

    if(ftell(encInfo->fptr_src_image)!=ftell(encInfo->fptr_dest_image))                                 // Check the offset of both pointer
    {
        return e_failure;
    }

    return e_success;
}

Status_e encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char imageBuffer[50];                                                                               // size of secret file is 4 bytes so for that we need 32 bytes from source bmp file
    
    fread(imageBuffer, 32, 1, encInfo->fptr_src_image);

    encode_size_to_lsb(file_size , imageBuffer);

    fwrite(imageBuffer, 32, 1, encInfo->fptr_dest_image);

    
    if(ftell(encInfo->fptr_src_image)!=ftell(encInfo->fptr_dest_image))                                 // Check the offset of both pointer
    {
        return e_failure;
    }

    return e_success;
}

Status_e encode_secret_file_data(EncodeInfo *encInfo)
{
    rewind(encInfo->fptr_secret);                                                                       // move pointer at starting position

    char secret_file_data[encInfo->size_secret_file];

    fread(secret_file_data, encInfo->size_secret_file, 1, encInfo->fptr_secret);

    char imageBuffer[8];

    for(int i=0; i<encInfo->size_secret_file; i++)                                                      // Generate the loop upto secret_file_size times
    {
        fread(imageBuffer, 8, 1, encInfo->fptr_src_image);
        
        encode_byte_to_lsb(secret_file_data[i] , imageBuffer);                                          // encode 1 byte of secret bmp file and store in imageBuffer

        fwrite(imageBuffer, 8, 1, encInfo->fptr_dest_image);
    }
    
    if(ftell(encInfo->fptr_src_image)!=ftell(encInfo->fptr_dest_image))                                 // Check the offset of both pointer
    {
        return e_failure;
    }

    return e_success;

}

Status_e copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{

    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)                                                             // Read 1 byte until EOF
    {
        fwrite(&ch, 1, 1, fptr_dest);                                                                   // Write that byte to destination
    }

    
    if(ftell(fptr_src)!=ftell(fptr_dest))                                                               // Check the offset of both pointer
    {
        return e_failure;
    }

    return e_success;

}

Status_e encode_byte_to_lsb(char data, char *image_buffer)                           // <-----
{
    int temp;
    for(int i=0; i<8; i++)                                                                              // we have 8 bits to store
    {
        if(data & (1<<i))                                                                               // Get the bit from an data
        {
            temp=1;
        }
        else
        {
            temp=0;
        }  
        
        image_buffer[i] = image_buffer[i] & (~1);                                                       // it clear lsb of one byte

        image_buffer[i] = image_buffer[i] | temp;                                                       // set the got bit into the lsb bit of imageBuffer[i]

    }
    return e_success;
}

Status_e encode_size_to_lsb(int size, char *imageBuffer)
{
    int temp;
    for(int i=0; i<32; i++)                                                                             // we have 32 bits to store
    {
        if(size & (1<<i))                                                                               // Get the bit from an data
        {
            temp=1;
        }
        else
        {
            temp=0;
        }  
        
        imageBuffer[i] = imageBuffer[i] & (~1);                                                         // it clear lsb of one byte

        imageBuffer[i] = imageBuffer[i] | temp;                                                         // set the got bit into the lsb bit of imageBuffer[i]

    }
    return e_success;
}

Status_e do_encoding(EncodeInfo *encInfo)
{
    if((open_files(encInfo))!=e_success)
    {
        return e_failure;
    }
    printf("File open successfully\n");


    if((check_capacity(encInfo))!=e_success)
    {
        return e_failure;
    }
    printf("Checked capacity successfully\n");


    if((copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_dest_image))!=e_success)
    {
        printf("Not copy header data (54 bytes) properly from source bmp file to destination bmp file\n");
        return e_failure;
    }
    printf("Copied header successfully from source .bmp file to destination .bmp file\n");


    if((encode_magic_string(MAGIC_STRING, encInfo))!=e_success)
    {
        printf("Magic string is not encoded properly\n");
        return e_failure;
    }
    printf("Encoded magic string successfully\n");


    if((encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo))!=e_success)
    {
        printf("secret file extension size is not encoded properly\n");
        return e_failure;
    }
    printf("Encoded secret file extension size successfully\n");


    if((encode_secret_file_extn(encInfo->extn_secret_file, encInfo))!=e_success)
    {
        printf("secret file extension size is not encoded properly\n");
        return e_failure;
    }
    printf("Encoded secret file extension successfully\n");


    if((encode_secret_file_size(encInfo->size_secret_file, encInfo))!=e_success)
    {
        printf("secret file size is not encoded properly\n");
        return e_failure;
    }
    printf("Encoded secret file size successfully\n");


    if((encode_secret_file_data(encInfo ))!=e_success)
    {
        printf("secret file data is not encoded properly\n");
        return e_failure;
    }
    printf("Encoded secret file data successfully\n");


    if((copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_dest_image))!=e_success)
    {
        printf("secret file data is not encoded properly\n");
        return e_failure;
    }
    printf("copied remaining source file data to destination bmp file successfully\n");



    fclose(encInfo->fptr_secret);                                                                       // Closing the opened files
    fclose(encInfo->fptr_dest_image);
    fclose(encInfo->fptr_src_image);
    
    
    return e_success;
}
