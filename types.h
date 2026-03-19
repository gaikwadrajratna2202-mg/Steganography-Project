#ifndef TYPES_H
#define TYPES_H

/* User defined types */
typedef unsigned int uint;

/* Status will be used in fn. return type */
typedef enum                                     // for encoding
{
    e_failure,
    e_success
} Status_e;

typedef enum                                     // for decoding
{
    d_failure,
    d_success
} Status_d;

typedef enum                                    // for checking operation is encode or decode
{
    e_encode,
    e_decode,
    e_unsupported
} OperationType;

#endif