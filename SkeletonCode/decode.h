#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"
#include "common.h"

typedef struct _DecodeInfo
{
    //Stego Image Info 
    char *stego_image_fname;
    FILE *fptr_stego_image;

    // Secret File Info 
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    long size_secret_file;

    // Memory management flag 
    int is_secret_fname_allocated;

    // Buffer for reading image data 
    unsigned char image_data[MAX_IMAGE_BUF_SIZE];

} DecodeInfo;



Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);


Status open_decode_files(DecodeInfo *decInfo);


Status do_decoding(DecodeInfo *decInfo);


Status decode_magic_string(DecodeInfo *decInfo);
Status decode_secret_file_extn_size(int *extn_size, DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo, int extn_size);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);


Status decode_string_from_image(unsigned char *data, int size, FILE *fptr_stego_image);

Status decode_integer_from_image(unsigned int *data, FILE *fptr_stego_image);

unsigned char decode_byte_from_lsb(unsigned char *image_buffer);

unsigned int decode_int_from_lsb(unsigned char *image_buffer);

#endif