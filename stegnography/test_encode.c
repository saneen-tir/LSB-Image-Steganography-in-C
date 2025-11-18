#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include <unistd.h>
#include "decode.h"

int main(int argc,char *argv[])
{
	
	uint img_size;



	if ( argc > 1 && strcmp(argv[1],"-h")==0)
	{
		printf("Usage format:\n");
		printf("  For encoding: ./a.out -e <input.bmp> <secret.txt|.c|.sh> [output.bmp]\n");
		printf("  For decoding: ./a.out -d <stego.bmp> [output.txt|.c|.sh]\n\n");
		return 1;
		
	}

	if(argc < 2 )
	{
		printf("Error: Insufficient arguments provided.\n");
		printf("For help, use: ./a.out -h\n");
		return 0;
	}

	

	


	//to read all the cla,store the extension,store filenames etc.
	if(check_operation_type(argv) == e_encode )
	{
		if(argc < 4 || argc > 5)
		{
			printf("Error: Insufficient arguments provided.\n");
			printf("For help, use: ./a.out -h\n");
			return 1;
		}
		EncodeInfo encInfo; 
		if(read_and_validate_encode_args(argv,&encInfo) == e_failure )
		{
			return 1;
		}
		
		if(do_encoding(&encInfo) == e_success)
		{
			//printf("INFO: ## Encoding Successfull ##\n");
		}
	}
	else if(check_operation_type(argv) == e_decode)
	{
		printf("INFO: ## Decoding Procedure Started ##\n");
		if(argc < 3 || argc > 4)
		{
			printf("Error: Insufficient arguments provided.\n");
			printf("For help, use: ./a.out -h\n");
			return 1;
		}
		DecodeInfo decInfo; 
		if(read_and_validate_decode_args(argv,&decInfo) == d_failure)
		{
			return 1;
		}
		if(do_decoding(&decInfo) == d_success)
		{
			printf("INFO: ## Decoding Successfull ##\n");
		}
	}
	


	return 0;
}





Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
	char *exten;
	if(!strstr(argv[2],".bmp"))
	{
		printf("Error: The 3rd argument must be a .bmp file.\n");
		return e_failure;
	}
	if(!(exten = strstr(argv[3],".txt")) && !(exten = strstr(argv[3],".c")) && !(exten = strstr(argv[3],".sh")) )
	{
		printf("Error: The 4th argument must be a .txt, .c, or .sh file.\n");
		return e_failure;
	}

	//to store the extension of secret file
	strcpy(encInfo->extn_secret_file,exten);
	//printf("len-%ld\n",strlen(encInfo->extn_secret_file));

	if(argv[4] == NULL)
	{
		encInfo->stego_image_fname = "stego.bmp";
		if(encInfo->fptr_stego_image==NULL)
		{
			printf("New file not created\n");
			return 1;
		}

		printf("File not mentioned.Creating stego.bmp(default)..\n");
	}
	else
	{
		if(!strstr(argv[4],".bmp"))
		{
			printf("Error: The 5th argument must be a .bmp file.\n");
			return e_failure;
		}
		encInfo->stego_image_fname = argv[4] ;
		//this is not possible coz, strcpy is used only if stego_image_fname is an array strcpy(encInfo->stego_image_fname,argv[4]);
	}

	//encInfo->fptr_stego_image = fopen(encInfo -> stego_image_fname,"w");
	//store names of image and secret file
	encInfo->src_image_fname=argv[2];
	encInfo->secret_fname=argv[3];

	return e_success;
}
