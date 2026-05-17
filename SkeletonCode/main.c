#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(int argc, char *argv[])
{
    if (argc < 2)
        return e_unsupported;
    // If no operation flag provided, return unsupported

    if(!strcmp( argv[1], "-e"))
       return e_encode;
      // strcmp returns 0 if strings are equal → select encode mode

    else if(!strcmp( argv[1], "-d"))
       return e_decode;
       // Select decode mode if "-d" is given

    else  
       return e_unsupported;
       // Any other flag is invalid
}



// argc → number of command-line arguments
// argv → array of argument strings
int main(int argc, char *argv[])
{
    //res = check_operationType(argv);

    //res -> e_encode -> read_and_validate_encodde_arg(); -> do_encoding();

    //res -> e_decode -> read_and_validate_decode_arg();  -> do_decoding();

    //res -> e_usupported -> error -> terminate


   OperationType op_type;  // Enum variable to store selected operation type (encode/decode)
   EncodeInfo encInfo;     // Structures used to store all encode/decode related information
   DecodeInfo decInfo;     // Determine operation mode based on command-line argument

   op_type = check_operation_type(argc, argv);
   // Determine operation mode based on command-line argument

   if (op_type == e_encode)
   // If user selected encode operation
   {
        // Encoding requires at least 4 arguments: program -e input.bmp secret_file
        if (argc < 4)
            {
                printf("Usage:\n");
                printf("Encoding: %s -e <input.bmp> <secret_file> [output.bmp]\n", argv[0]);
                return 1;
            }


            printf("Encoding selected\n");
            
            // Validate arguments before starting encoding
            // Pass structure by address to allow function to modify original structure
            // Perform complete encoding process
            // Return non-zero value to indicate program termination (commonly used for error/exit)
            if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
            {
                printf("ERROR: Invalid encode arguments\n");
                return 1;
            }
            else
            {
                printf("read_and_validate function completed successfully\n");

            }



            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding function completed successfully\n");
                return 0;
            }
            else
            {
                printf("ERROR: Encoding failed\n");
                return 1;
            }


        }
        else if (op_type == e_decode)
        // If user selected decode operation
        {
            // Decoding requires at least 3 arguments: program -d stego.bmp
            if (argc < 3)
            {
                printf("Usage:\n");
                printf("Decode: %s -d <stego.bmp> [output]\n", argv[0]);
                return 1;
            }
            printf("Decoding selected\n");


            // Validate decoding arguments before proceeding
            // Perform complete decoding process
            if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
            {
                printf("ERROR: Invalid decode arguments\n");
                return 1;
            }
                

            if (do_decoding(&decInfo) == e_success)
            {
                printf("Decoding completed successfully\n");

            }
                
            else
            {
                printf("Decoding failed\n");
                return 1;

            }
                
            
        }
        // If user enters invalid flag (not -e or -d)
        else
        {
            // Inform user about invalid operation
            printf("Usage:\n");
            printf("Encoding: ./a.out -e <input.bmp> <secret_file> [output.bmp]\n");
            printf("Usage:\n");
            printf("Decode: ./a.out -d <stego.bmp> [output]\n");
            printf("Unsupported operation\n");
            return 1;
        }
    return 0;
}
