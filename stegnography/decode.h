#ifndef DECODE_H
#define DECODE_H

#include "types.h"

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *src_image_fname; //to store the source image name
    FILE *fptr_src_image; // to store the address of src image  
    //char image_data[MAX_IMAGE_BUF_SIZE]; //to store the 8 bytes read from image

    /* Secret File Info */
    char *buf_name; //store the temp name of decoded file
    char* decoded_name; //store the name after concatenation
    FILE *fptr_decoded_file; // to store the address of secret.txt file

    char* extn_secret_file; //to store extension of secret file(.txt,.c) 
    int extn_size;//to store size of extension of secret file

    char* secret_data; //to store the secret data
    long size_secret_file;//to store size of secret file


} DecodeInfo;


/* Read and validate decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* decoded and compared Magic String , if not matches , program will fail  */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* decode secret file extenstion size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode function, which does the real encoding */
Status decode_data_from_image(char *data, int size, FILE *fptr_src_image);

/*Used to write the encoded secret data into a new/default file*/
Status write_to_file(char* data,char* dest_name,FILE* fptr_dest);

/* decode a byte into LSB of image data array */
char decode_bytes_from_lsb(char *image_buffer);


/* Decode size into LSB of image data array */
int decode_size_from_lsb(char *image_buffer);

#endif
