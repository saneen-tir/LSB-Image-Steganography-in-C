#include <stdio.h>
#include "decode.h"
#include "types.h"
#include <string.h>
#include <unistd.h>
#include "common.h"
#include <stdlib.h>

Status do_decoding(DecodeInfo *decInfo)
{
    printf("INFO: Opening required files\n");
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname,"r");
    printf("INFO: opened %s\n",decInfo->src_image_fname);

    if(decInfo->fptr_src_image == NULL)
    {
        printf("ERROR: Opening %s has failed\n",decInfo->src_image_fname);
        return d_failure;
    }

    fseek(decInfo->fptr_src_image , 54 , SEEK_SET);
    //printf("INFO: skipped 54 bytes header.\n");


    if(decode_magic_string(MAGIC_STRING,decInfo) == d_success)
    {
        printf("INFO: Done\n");
    }
    else
    {
        printf("ERROR: Magic string signature did not match\n");
        return d_failure;
    }

    if(decode_secret_file_extn_size(decInfo) == d_success)
    {
        //printf("extn size is %d\n",decInfo->extn_size);
        printf("INFO: Done\n");
    }
    if(decode_secret_file_extn(decInfo) == d_success)
    {
        //printf("Extension is %s\n",decInfo->extn_secret_file);
        printf("INFO: Done\n");
    }
    

    //concatenating the extension with the given file name 
    decInfo->decoded_name = malloc(strlen(decInfo->buf_name)+strlen(decInfo->extn_secret_file)+1);
    strcpy(decInfo->decoded_name,decInfo->buf_name);
    strcat(decInfo->decoded_name,decInfo->extn_secret_file);


    printf("INFO: created %s\n",decInfo->decoded_name);

    if(decode_secret_file_size(decInfo) == d_success)
    {
        printf("INFO: Done\n");
    }

    if(decode_secret_file_data(decInfo) == d_success)
    {

        printf("INFO: Done\n");
    }

    fclose(decInfo->fptr_src_image);    
    //fclose(decInfo->fptr_decoded_file);(already closed)
    free(decInfo->decoded_name);   
    free(decInfo->extn_secret_file); 


    return d_success;



    
}




Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    printf("INFO: Decoding magic string signature\n");

    char decoded_magic_string[strlen(magic_string)+1];
    decode_data_from_image(decoded_magic_string,strlen(magic_string),decInfo->fptr_src_image);
    decoded_magic_string[strlen(magic_string)]='\0';
    


    printf("Decoded magic string : %s\n",decoded_magic_string);
    if(strcmp(decoded_magic_string,magic_string)==0)
    {
        return d_success;
    }
    return d_failure;
}


Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Output file extension size\n");
    unsigned char image_data[32];
    fread(image_data,1,32,decInfo->fptr_src_image);
    decInfo->extn_size = decode_size_from_lsb(image_data);
    
    return d_success;
}


Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    printf("INFO: Decoding Output file extension\n");
    char* extn = malloc(decInfo->extn_size + 1);
    decode_data_from_image(extn, decInfo->extn_size,decInfo->fptr_src_image);
    extn[decInfo->extn_size] = '\0';
    decInfo->extn_secret_file = extn;
    
    return d_success;
    
}


Status decode_secret_file_size( DecodeInfo *decInfo)
{
    printf("INFO: Decoding %s file size\n",decInfo->decoded_name);
    unsigned char image_data[32];
    fread(image_data,1,32,decInfo->fptr_src_image);
    decInfo->size_secret_file = decode_size_from_lsb(image_data);
    return d_success;
}


Status decode_secret_file_data(DecodeInfo *decInfo)
{
     printf("INFO: Decoding %s file data\n",decInfo->decoded_name);
    char secret_data[decInfo->size_secret_file+1];
    decode_data_from_image(secret_data, decInfo->size_secret_file,decInfo->fptr_src_image);
    secret_data[decInfo->size_secret_file] = '\0';
    write_to_file(secret_data , decInfo->decoded_name , decInfo -> fptr_decoded_file);
    //printf("The decoded secret data is :\n%s\n",secret_data);
    return d_success;
}


Status write_to_file(char* data,char* dest_name,FILE* fptr_dest)
{
    //writes the secret file size number of characters to the new file
    printf("INFO: opening %s\n",dest_name);
    fptr_dest = fopen(dest_name,"w");

    if(fptr_dest==NULL)
    {
        printf("opening destination file failed\n");
        return d_failure;
    }

    printf("INFO: Writing secret data to %s\n",dest_name);
    fwrite(data,1,strlen(data),fptr_dest);

    fclose(fptr_dest);
}




Status decode_data_from_image(char *data, int size, FILE *fptr_src_image)
{
    unsigned char image_buffer[8];

    for(int i=0;i<size;i++)
    {
        fread(image_buffer,1,8,fptr_src_image);
        data[i] = decode_bytes_from_lsb(image_buffer);
    }
    
}

int decode_size_from_lsb(char *image_buffer)
{
    int new_int = 0;
    int temp;
    for(int i=0;i<32;i++)
    {
        temp = image_buffer[i] & 1 ;
        new_int = new_int | (temp << (32-i-1)) ;
    }
    return new_int;
}




char decode_bytes_from_lsb(char *image_buffer)
{
    char ch = 0;
    char temp;
    for(int i=0;i<8;i++)
    {
        temp = image_buffer[i] & 1 ;
        ch = ch | (temp << (8-i-1)) ;
    }
    return ch;
}











Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    
    if(!strstr(argv[2],".bmp") )
    {
        printf("Error: The 3rd argument must be a .bmp file.\n");
        return d_failure;
    }

    decInfo->src_image_fname = argv[2];

    if(argv[3] == NULL)
    {
        decInfo->buf_name = "output";
    }
    else
    {
        decInfo->buf_name = strtok(argv[3],".");
    }
    
    printf("INFO: Validation done.\n");
    //printf("out_name - %s\n",decInfo->buf_name);
    //printf("opened file name - %s\n",decInfo->src_image_fname);
}
