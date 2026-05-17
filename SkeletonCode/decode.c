#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "decode.h"
#include "common.h"

// Validate input arguments and extract stego image & output file name
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    
    char *ext = strrchr(argv[2], '.'); 

    // ext != NULL → dot exists
    // ext != argv[2] → filename does not start with dot
    // strcmp == 0 → ensure file extension is exactly ".bmp"
    if(ext != NULL && ext != argv[2] && strcmp(ext, ".bmp") == 0)   // reject .bmp, jhg.bmp.pdf
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Input file must be .bmp\n");
        return e_failure;
    }

    decInfo->is_secret_fname_allocated = 0;
    if (argv[3] != NULL)
    {
        char *dot = strrchr(argv[3], '.');

        if (dot != NULL && dot != argv[3])
        {
            // Pointer subtraction to calculate filename length before extension
            int len = dot - argv[3];

            decInfo->secret_fname = malloc(len + 1);
            // Allocate memory for filename + 1 byte for null terminator
            strncpy(decInfo->secret_fname, argv[3], len);
            decInfo->secret_fname[len] = '\0';
            decInfo->is_secret_fname_allocated = 1;
        }
        else
        {
            decInfo->secret_fname = argv[3];
        }
    }
    else
    {
        decInfo->secret_fname = "output";
    }

    return e_success;
}



// Perform complete decoding process step by step
Status do_decoding(DecodeInfo *decInfo)
{
    // Open stego image file
    if (open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }
    else
    {
        printf("open decode files function completed successfully\n");
        
    }
        

    //Skip first 54 bytes because BMP header size is 54 bytes
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // Decode and verify magic string
    if (decode_magic_string(decInfo) == e_failure)
    {
        return e_failure;
    }
    else
    {
        printf("decode magic string function completed successfully\n");
        
    }


    // Decode secret file extension size
    int extn_size;
    if(decode_secret_file_extn_size(&extn_size, decInfo) == e_failure)
    {
        printf("ERROR: Failed to decode secret file extn size\n");
        return e_failure;
    }
    else
    {
        printf("decode secretfile extn size function completed successfully\n");
        
    }


    // Decode secret file extension
    if(decode_secret_file_extn(decInfo, extn_size) == e_failure)
    {
        printf("ERROR: Failed to decode secretfile extn\n");
        return e_failure;
    }
    else
    {
        printf("decode secretfile extn function completed successfully\n");
        
    }

    // Create output file with decoded extension
    // Create output file 
    char output_fname[50];
    strcpy(output_fname, decInfo->secret_fname);
    strcat(output_fname, decInfo->extn_secret_file);


    decInfo->fptr_secret = fopen(output_fname, "wb");
    // Open output file in binary mode to correctly write decoded data

    if (decInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to create output file %s\n", output_fname);

        fclose(decInfo->fptr_stego_image);

        return e_failure;
    }


    // Decode secret file size
    if(decode_secret_file_size(decInfo) == e_failure)
    {
        printf("ERROR: Failed to decode secretfile size\n");
        return e_failure;
    }
    else
    {
        printf("decode secretfile size function completed successfully\n");
    }

    // Decode secret file data and write to output file

    if(decode_secret_file_data(decInfo) == e_failure)
    {
        printf("ERROR: Failed to decode secretfile data\n");
        return e_failure;
    }
    else
    {
        printf("decode secretfile data function completed successfully\n");
    }

    // Close files and free allocated memory
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_secret);
    if(decInfo->is_secret_fname_allocated)
    free(decInfo->secret_fname);

    return e_success;
}



// Open stego image file in read binary mode
Status open_decode_files(DecodeInfo *decInfo)
{
    // Open in binary mode to avoid data corruption in image files
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open stego image %s\n", decInfo->stego_image_fname);

        return e_failure;
    }

    return e_success;
}



// Decode a string from LSBs of image bytes
// Typecasting char* to unsigned char* to match function parameter and avoid sign issues
Status decode_string_from_image(unsigned char *data, int size, FILE *fptr_stego_image)
{
    // 8 image bytes are required to decode one character (1 byte)
    unsigned char buffer[8];

    for(int i = 0; i < size; i++)
    {
        fread(buffer, 1, 8, fptr_stego_image);

        data[i] = decode_byte_from_lsb(buffer);
    }

    return e_success;
}


// Extract one byte of data from 8 LSBs of image buffer
// Typecasting to ensure correct byte-level decoding
unsigned char decode_byte_from_lsb(unsigned char *image_buffer)
{
    unsigned char data = 0;

    for (int i = 0; i < 8; i++)
    {
        // AND with 1 to extract only Least Significant Bit (LSB)
        unsigned char bit = image_buffer[i] & 1;

        // Shift extracted bit to correct position and combine using OR 
        data = data | (bit << i);
    }

    return data;
}



// Decode a 32-bit integer from image LSB
Status decode_integer_from_image(unsigned int *data, FILE *fptr_stego_image)
{
    // 32 image bytes are required to decode one 32-bit integer
    unsigned char buffer[32];
    
    fread(buffer, 1, 32, fptr_stego_image); 

    *data = decode_int_from_lsb(buffer);                                                                                                                                                                               

    return e_success;
}



// Extract 32-bit integer from 32 LSBs of image buffer

unsigned int decode_int_from_lsb(unsigned char *image_buffer)
{
    unsigned int data = 0;

    for (int i = 0; i < 32; i++)
    {
        // get LSB from image byte 
        unsigned int bit = image_buffer[i] & 1;

        // set that bit into data 
        data = data | (bit << i);
    }

    return data;
}




// Decode and verify magic string to validate encoded image

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[sizeof(MAGIC_STRING)];

    if (decode_string_from_image((unsigned char *)magic, sizeof(MAGIC_STRING) - 1, decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    // Manually add null character to make it a proper C string
    magic[sizeof(MAGIC_STRING) - 1] = '\0';
    
    // Validate that image contains encoded data using magic string verification
    if (strcmp(magic, MAGIC_STRING) != 0)
    {
        printf("ERROR: Magic string mismatch\n");
        return e_failure;
    }

    return e_success;
}


// Decode size of secret file extension

Status decode_secret_file_extn_size(int *extn_size, DecodeInfo *decInfo)
{
    // Using unsigned int because we decode 32 bits and file sizes are non-negative
    unsigned int value;

    if(decode_integer_from_image(&value, decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    // Typecasting unsigned int to int since extension size will always be small positive value
    *extn_size = (int) value;

    return e_success;
}


// Decode secret file extension from image

Status decode_secret_file_extn(DecodeInfo *decInfo, int extn_size)
{
    if (decode_string_from_image((unsigned char *) decInfo->extn_secret_file, extn_size, decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    // Add null terminator after decoding extension
    decInfo->extn_secret_file[extn_size] = '\0';
    return e_success;
}


// Decode original secret file size

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    unsigned int value;

    if(decode_integer_from_image(&value, decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    // Typecasting to long to safely store larger file sizes
    decInfo->size_secret_file = (long) value;

    return e_success;
}



// Decode secret file data byte by byte and write to output file
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    unsigned char bytes;

    // Loop exactly file_size times to decode complete secret data
    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        if (decode_string_from_image(&bytes, 1, decInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }

        fwrite(&bytes, 1, 1, decInfo->fptr_secret);
    }

    return e_success;
}




