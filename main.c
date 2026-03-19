// LSB Image Digital Stignography
/*
Name :- Rajratna Milind Gaikwad
Project :- LSB Image Digital Steganography
Description :-  This project hides secret data inside an image.
                It works by changing the smallest bits (LSB) of image pixels.
                These changes are so small that the image looks the same.
                The hidden data can be text or any file.
                Only someone with the correct method can extract the data.
                It is used for secure and private communication.
*/



#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if(argc<2)                                                                
    {
        printf("Error: Please check argument\n");
        printf("---> For encoding, use -e as a second argument\n---> For decoding, use -d as a second argument\n");
        return 0;
    }

    if(check_operation_type(argv[1])==e_encode)
    {

        EncodeInfo encInfo;

        if((read_and_validate_encode_args(argc, argv, &encInfo))!=e_success)                        // check validation of arguments
        {
            return 0;
        }
        printf("Validated All arguments passed by user\n");

        
        if((do_encoding(&encInfo))!=e_success)                                                      // doing encoding
        {
            return 0;
        }
        printf("\nEncoded Successfully...\n\n");

    }
    else if(check_operation_type(argv[1])==e_decode)
    {

        DecodeInfo decInfo;

        if((read_and_validate_decode_args(argc, argv, &decInfo))!=d_success)                        // check validation of arguments
        {
            return 0;
        }
        printf("Validated All arguments passed by user\n");


        if((do_decoding(&decInfo))!=d_success)                                                      // doing decoding
        {
            return 0;
        }
        printf("\nDecoded Successfully...\n\n");
    }
    else 
    {
        
        printf("Error: Please check second argument\n");
        printf("---> For encoding, use -e as a second argument\n---> For decoding, use -d as a second argument\n");
        return 0;
    }
   

}

OperationType check_operation_type(char *symbol)
{
    if((strcmp(symbol,"-e"))==0)                                                                    // argument for encoding
    {
        return e_encode;
    }
    else if ((strcmp(symbol,"-d"))==0)                                                              // for decoding
    {
        return e_decode;
    }
    else                                                                                            // if not both
    {
        return e_unsupported;
    }

}