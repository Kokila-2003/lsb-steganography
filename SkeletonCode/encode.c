#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include <limits.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // Using strrchr() to get last dot to correctly validate extension even if filename has multiple dots
    char *ext = strrchr(argv[2], '.'); 

    // ext != NULL → dot exists
    // ext != argv[2] → filename does not start with dot
    // strcmp == 0 → ensure extension is exactly ".bmp"
    if(ext != NULL && ext != argv[2] && strcmp(ext, ".bmp") == 0)   // reject .bmp, jhg.bmp.pdf
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Source image must be a .bmp file\n");
        return e_failure;
    }

    //argv[3] -> .txt -> encInfo->secret_fname = argv[3] -> strcpy(encInfo->extn_secret_file, strstr(argv[3], "."))

    //project must support any file type secret.pdf secret.c secret.doc secret.png
    ext = strrchr(argv[3], '.');    //last occurrence of a character in a string(here . it will return the address)

    if (ext != argv[3] && ext != NULL)
    {
        encInfo->secret_fname = argv[3];
        // Store extension (e.g., .txt, .pdf) to encode it inside image
        strcpy(encInfo->extn_secret_file, ext);
    }
    else
    {
        printf("ERROR: Secret file must have a valid extension\n");
        printf("VALID : secret.txt\nVALID : secret.pdf\nINVALID : secret\nINVALID : .txt\n");
        return e_failure;
    }
       

    //argv[4] -> NULL-> store "stego.bmp" in structure
        //   -> no NULL -> .bmp -> store argv[4] in structure

    // If output name not provided, use default "stego.bmp"    
    if(argv[4] == NULL)
    {
        encInfo->stego_image_fname = "stego.bmp";
    }   
    else if(strrchr(argv[4],'.') != NULL  && strcmp( strrchr( argv[4],'.'), ".bmp") == 0)
    {
        encInfo->stego_image_fname = argv[4];
    }
    else 
    {
        printf("ERROR: Output file must be a .bmp image\n");
        return e_failure;
    } 
     
       

    return e_success;
}



Status do_encoding(EncodeInfo *encInfo)
{
    // open_files() == e_failure -> error -> return e_failure
    if(open_files(encInfo) == e_failure)
    {
        printf("ERROR: File opening failed\n");
        return e_failure;
    }
    else
    {
        printf("File opening completed successfully\n");
        
    }


    //check_capacity() == e_failure -> error -> return e_failure
    if(check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Insufficient image capacity\n");
        return e_failure;
    }
    else
    {
        printf("check_capacity function completed successfully\n");
        
    }


    //copy_bmp_header() == e_failure -> error -> return e_failure
    if(copy_bmp_header(encInfo) == e_failure)
    {
        printf("ERROR: Failed to copy BMP header\n");
        return e_failure;
    }
    else
    {
        printf("copy_bmp_header function completed successfully\n");
        
    }

    //encode_magic_string() == e_failure -> error -> return e_failure
    
    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("ERROR: Failed to encode_magic_string\n");
        return e_failure;
    }
    else
    {
        printf("encode_magic_string function completed successfully\n");
        
    }

    // Encode extension size 
    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("ERROR: Failed to encode magic string\n");
        return e_failure;
    }
    else
    {
        printf("encode_secret_file_extn_size function completed successfully\n");
        
    }

    // Encode extension
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        printf("ERROR: Failed to encode secretfile extn\n");
        return e_failure;
    }
    else
    {
        printf("encode_secret_file_extn function completed successfully\n");
        
    }

    // Encode secret file size 
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("ERROR: Failed to encode secretfile size\n");
        return e_failure;
    }
    else
    {
        printf("encode_secret_file_size function completed successfully\n");
        
    }


    //  Encode secret file data 
    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("ERROR: Failed to encode secret data\n");
        return e_failure;
    }
    else
    {
        printf("encode_secret_file_data function completed successfully\n");
        
    }

    //  Copy remaining image data 
    if (copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to copy remaining image data\n");
        return e_failure;
    }
    else
    {
        printf("copy_remaining_img_data function completed successfully\n");
        
    }


    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}




/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    // Open image in binary mode to prevent corruption of pixel data
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);


        // Close previously opened file to prevent resource leak
        fclose(encInfo->fptr_src_image);   //If secret file opening fails ,Source image file remains open that causes resource leak.
    	return e_failure;
    }

    // Stego Image file
    // Open output image in binary mode to correctly write encoded pixels
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);
    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}




//Subtracts 54-byte BMP header and multiplies required size by 8 (1 bit per image byte).
Status check_capacity(EncodeInfo *encInfo)
{
    // Calculate total pixel data size of BMP image
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    // Subtract 54 bytes because BMP header should not be modified
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    // Multiply by 8 because each secret bit needs 1 image byte (LSB method)
    if((encInfo->image_capacity - 54) >= (strlen(MAGIC_STRING) + sizeof(int) + strlen(encInfo->extn_secret_file) + sizeof(int) + encInfo->size_secret_file )*8)  //If available space is exactly equal to required space,encoding will succeed safely.
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}




//Uses fseek() and ftell(), then resets file pointer using rewind().
long get_file_size(FILE *fptr)
{
    // Move file pointer to end to calculate file size
    fseek(fptr, 0, SEEK_END);
    // ftell() returns total bytes from beginning to current pointer
    long size = ftell(fptr);
    // Reset file pointer back to beginning after size calculation
    rewind(fptr);
    return size;
}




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
    return width * height * 3;
}




Status copy_bmp_header(EncodeInfo *encInfo)
{
    // BMP header size is fixed 54 bytes
    char header[54];

    fseek(encInfo->fptr_src_image, 0, SEEK_SET);
    fread(header, 1, 54, encInfo->fptr_src_image);
    fwrite(header, 1, 54,encInfo->fptr_stego_image);

    return e_success;
}



Status encode_string_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    // 8 image bytes required to encode 1 character (8 bits)
    unsigned char arr[8];
    for(int i = 0; i < size; i++)
    {
        fread(arr, 8, 1, fptr_src_image);
        // Embed 1 character into 8 image bytes using LSB
        encode_byte_to_lsb(data[i], arr);
        fwrite(arr, 8, 1, fptr_stego_image);
    }
    return e_success;

}




void encode_byte_to_lsb(unsigned char data,unsigned char image_buffer[])
{
    for(int i = 0; i < 8; i++)
    {
        // Clear LSB of image byte using bitwise AND with ~1
        image_buffer[i] = image_buffer[i] & (~1);
        // Extract i-th bit of data using right shift and AND 1
        unsigned char get = (data >> i) & 1;
        // Set LSB with secret bit using OR operation
        image_buffer[i] = image_buffer[i] | get;   
    }

}




Status encode_integer_to_image(unsigned int data, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    // 32 image bytes required to encode 32-bit integer
    unsigned char arr[32];
    
        fread(arr, 32, 1, fptr_src_image);
        encode_byte_to_lsb_integer(data, arr);
        fwrite(arr, 32, 1, fptr_stego_image);
    
    return e_success;

}




void encode_byte_to_lsb_integer(unsigned int data,unsigned char image_buffer[])
{
    for(int i = 0; i < 32; i++)
    {
        image_buffer[i] = image_buffer[i] & (~1);
        // Extract i-th bit from integer data
        unsigned int get = (data >> i) & 1;
        image_buffer[i] = image_buffer[i] | get;   
    }

}


// const used because magic string should not be modified inside function
//const char* ensures function does not accidentally modify original string.
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    return encode_string_to_image(magic_string, strlen(magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
}



// Store extension length so decoder knows how many bytes to read
Status encode_secret_file_extn_size(int extn_size, EncodeInfo *encInfo)
{
    return encode_integer_to_image(extn_size,encInfo->fptr_src_image,encInfo->fptr_stego_image);
}





Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    return encode_string_to_image(file_extn, strlen(file_extn), encInfo->fptr_src_image, encInfo->fptr_stego_image);
}




Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    // Ensure file size fits within 32-bit integer before encoding
    if (file_size > INT_MAX)
    {
        printf("ERROR: File too large to encode\n");
        return e_failure;
    }

    // Typecast long to unsigned int because we encode only 32 bits
    //We typecast to match function parameter and because file size is non-negative.
    return encode_integer_to_image((unsigned int)file_size, encInfo->fptr_src_image, encInfo->fptr_stego_image);
}




Status encode_secret_file_data(EncodeInfo *encInfo)
{
    unsigned char byte;
    unsigned char buffer[8];
    // Reset secret file pointer before starting encoding
    rewind(encInfo->fptr_secret);
    // Read secret file byte-by-byte for encoding
    while(fread(&byte, 1, 1,encInfo->fptr_secret) == 1)
    {
        fread(buffer, 8, 1,encInfo->fptr_src_image);
        encode_byte_to_lsb(byte, buffer);
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;     
}




Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    // Copy remaining unmodified image bytes after encoding
    char remaining;
    while(fread(&remaining, 1, 1,fptr_src) == 1)
    {
        fwrite(&remaining, 1, 1, fptr_dest);
    }
    return e_success;
}
