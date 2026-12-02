/*
Name        : Aishwarya Sanjay Mali
Date        : 29-10-2026
Project     : Stegsnography
Description : Developed a C-based project to hide secret text files inside BMP images using the Least Significant
              Bit (LSB) technique. The project supports encoding secret data into an image and decoding it to 
              retrieve the original data. It uses file handling, bitwise operations, and command-line arguments 
              to perform secure data hiding and retrieval.
*/

#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    // check do_encoding(&encInfo) is returning e_success or e_failure
    // failure -> print error msg and stop
    // success -> print success msg and stop
   
    //step 1 -> check check_operation_type(argv[1]) is returning e_encode or not
    // yes -> EncodeInfo encInfo;
    
    if (argc < 2)
    {
        printf("Error: Please provide an operation type\n");
        return 1;
    }

    if (check_operation_type(argv[1]) == e_encode)
    {
        EncodeInfo encInfo;

        // check read_and_validate_encode_args(argv, &encInfo) is returning e_success or e_failure
        // failure -> print error msg and stop
        // success -> print success msg 
     
       // Step 2: Validate arguments
        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Error: Invalid arguments\n");
            return 1;
        }
        printf("Arguments validated successfully\n");

        // Step 3: Perform encoding
        if (do_encoding(&encInfo) == e_failure)
        {
            printf("Error: Encoding failed\n");
            return 1;
        }

        printf("Encoding completed successfully\n");
    }
    else if (check_operation_type(argv[1]) == e_decode)
    {
        DecodeInfo decInfo;
        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Error: Invalid decoding arguments\n");
            return 1;
        }
        if (do_decoding(&decInfo) == e_failure)
        {
            printf("Error: Decoding failed\n");
            return 1;
        }

         printf("Decoding completed successfully\n");
    }
    else
    {
        printf("Error: Unsupported operation\n");
        return 1;
    }

    return 0;
}

OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
        // yes -> return e_encode
     if (strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }

    
    // step 2 -> check symbol is -d or not
        // yes -> return e_decode
    if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }
     return e_unsupported;

}
