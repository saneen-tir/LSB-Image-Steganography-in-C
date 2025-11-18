#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include <string.h>
#include <unistd.h>
Status check_capacity(EncodeInfo *encInfo);


/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */


 OperationType check_operation_type(char *argv[])
 {
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }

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

    //rewind the offset for beautiful.bmp
    rewind(fptr_image);

    printf("Size of image = %u\n",width * height * 3);

    // Return image capacity
    return width * height * 3;
}




uint get_file_size(FILE *fptr)
{
    //uint size;
    fseek(fptr,0,SEEK_END);
    printf("Size of secret file = %lu\n",ftell(fptr));
    
    return ftell(fptr);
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
    
    printf("INFO: Opening required files\n");
   
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");//perror-to print the reason for error
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->src_image_fname);

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->secret_fname);

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    printf("INFO: Opened %s\n",encInfo->stego_image_fname);


    // No failure return e_success
    return e_success;
}







Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        
        sleep(1);
        printf("INFO: Opening files done.\n");
    }
    else
    {
        return e_failure;
    }    
    
    
    if(check_capacity(encInfo) == e_success)
    {
    
        printf("INFO: Found OK\n");
    }
    else
    {
        return e_failure;
    }

    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("INFO: Done.\n");
    }
    else
    {
        return e_failure;
    }

    if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
    {
        printf("INFO: Done.\n");
    }
    else
    {
        return e_failure;
    }

    if(encode_secret_file_extn_size(encInfo->extn_secret_file,encInfo) == e_success)
    {
        printf("INFO: Done.\n");
    }
    else
    {
        return e_failure;
    }

    if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo)==e_success)
    {
        printf("INFO: Done.\n");
    }
    else
    {
        return e_failure;
    }

    if(encode_secret_file_size(encInfo->size_secret_file ,encInfo)==e_success);
    {
        printf("INFO: Done.\n");
    }
    
    

    if(encode_secret_file_data(encInfo) == e_success);
    {
        printf("INFO: Done.\n");
    }
    
    

    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("INFO: Done.\n");
    }
    else
    {
        return e_failure;
    } 
        
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);
    
    return e_success;
}
        
    
/*
        
            if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image))
            {
                printf("header copied succssfully");
                copy header content into newly created file
                if(encode_magic_string(MAGIC_STRING , encInfo) == e_success)
                {
                    printf("magic string encoded successfully");

                }
                if(encode_secret_file_extn_size(encInfo->extn_secret_file,encInfo) == e_success)
                {

                }
                //encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
                Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo);

            }
        }

        //extension , extension size are passed
        //data , data size
        //magic string - secret code to know which file
        //while encoding , also pass the bytes of txt file

    }
    }






*/
Status check_capacity(EncodeInfo *encInfo)
{

     printf("INFO: checking for %s capacity to handle %s\n",encInfo->src_image_fname,encInfo->secret_fname);
    //to get the size of beautiful.bmp
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    int m_len = strlen(MAGIC_STRING);


    //to get the secret file size
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if(encInfo->image_capacity >= ((54+ m_len +4+4+4+ encInfo->size_secret_file)*8))
    {
        printf("INFO: Done.\n");
        return e_success;
    }
    printf("INFO: Image do not have the capacity to store the text\n");
    return e_failure;
}







Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    //directly read 54 bytes from image and write to new file
    printf("INFO: Copying image header\n");
    char image_buff[54];

    fread(image_buff,1,54,fptr_src_image);
    fwrite(image_buff,1,54,fptr_dest_image);

    return e_success;
}





Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("INFO: Encoding magic string\n");
    //printf("mgic string - %s\n",magic_string);
    encode_data_to_image(magic_string,strlen(magic_string),encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    //read 32 bytes from beautiful.bmp 
    printf("INFO: Encoding %s extension size\n",encInfo->secret_fname);

    char image_buffer[32];
    fread(image_buffer,1,32,encInfo->fptr_src_image);
    encode_size_to_lsb(strlen(file_extn),image_buffer);
    fwrite(image_buffer,1,32,encInfo->fptr_stego_image);
    return e_success;
}


Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    printf("INFO: Encoding %s extension\n",encInfo->secret_fname);
    encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    printf("INFO: Encoding %s File size\n",encInfo->secret_fname);
    char image_buffer[32];
    fread(image_buffer,1,32,encInfo->fptr_src_image);
    encode_size_to_lsb(file_size,image_buffer);
    fwrite(image_buffer,1,32,encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("INFO: Encoding %s File data\n",encInfo->secret_fname);
    rewind(encInfo->fptr_secret);
    unsigned char buffer[encInfo->size_secret_file];
    fread(buffer,1,encInfo->size_secret_file,encInfo->fptr_secret);
    encode_data_to_image(buffer,encInfo->size_secret_file,encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;;

}


Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    printf("INFO: Copying left over data\n");
    int ch;
    while((ch=getc(fptr_src)) != EOF)
    {
        putc(ch,fptr_dest);
    }
    return e_success;
}










Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    unsigned char image_buffer[8];
    //printf("magic string:\n");
    for(int i=0;i<size;i++)
    {
        fread(image_buffer,1,8,fptr_src_image); //read 8 bytes from beautiful.bmp4
        encode_byte_to_lsb(data[i],image_buffer);
        fwrite(image_buffer,1,8,fptr_stego_image);//writing encoded 8 bytes
    }   

    return e_success;
}


Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //check if the desired bit of data is 1 or not , if 1 , perform operation 1 , else 2
    for(int i=0;i<8;i++)
    {
        if((data & (1<<(8-i-1))))
        {
            image_buffer[i] = image_buffer[i] | 1;
        }
        else
        {
            image_buffer[i] = image_buffer[i] & (~1);
        }
    }

/*
    char ch1 = 0;
    for(int i=0;i<8;i++)
    {
        char temp = image_buffer[i] & 1 ;
        ch1 = ch1 | (temp << (8-i-1)) ;
    }
    printf("%c\n",ch1);

    /*char ch1 = 0;
    for(int i=0;i<8;i++)
    {
        char temp = image_buffer[i] & 1 ;
        ch1 = ch1 | (temp << (8-i-1)) ;
    }
    printf("%c\n",ch1);
    */

    

}







Status encode_size_to_lsb(int size, char *image_buffer)
{
    for(int i=0;i<32;i++)
    {
        if((size & (1<<(32-i-1))))
        {
            image_buffer[i] = image_buffer[i] | 1;
        }
        else
        {
            image_buffer[i] = image_buffer[i] & (~1);
        }
    }

/*
    int ch1 = 0;
    for(int i=0;i<32;i++)
    {
        int temp = image_buffer[i] & 1 ;
        ch1 = ch1 | (temp << (32-i-1)) ;
    }
    printf("%d\n",ch1);*/
}








