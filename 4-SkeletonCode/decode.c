#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "decode.h"
#include "common.h"
#include "types.h"

/* function to open files */
Status open_file(DecodeInfo * decInfo)
{
	decInfo ->  d_fptr_stego_image = fopen( decInfo -> d_stego_image_fname , "r");
        if (decInfo->d_fptr_stego_image == NULL)
        {
        	perror("fopen");
        	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->d_stego_image_fname);

        	return e_failure;
    	}
	return e_success;	
}

/* function to perform encoding */
Status do_decoding(DecodeInfo * decInfo)
{
	//function call for opening files
	if(open_file(decInfo)==e_failure)
	{
		printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : FILE OPENING FAILED!!!\n\n");
	}
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : FILE OPENING SUCCESSFUL !!!\n\n");

	//function call for decoding magic string
	if(decode_magic_string(MAGIC_STRING,decInfo)== e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"INFO"RESET" : DECODING MAGIC STRING FAILED!!!\n\n");
		return e_failure;
	}
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : DECODING MAGIC STRING SUCCESSFUL !!!\n\n");
	
	//function call for decoding secret file extension size
	if(decode_secret_file_extn_size(decInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : DECODING EXTENSION FILE SIZE FAILED!!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : DECODING EXTENSION FILE SIZE SUCCESSFUL!!!\n\n");
	
	//function callc for decoding secret file extension
	if( decode_secret_file_extn(decInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" :  DECODING FILE EXTENSION FAILED!!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
        printf(GREEN"INFO"RESET" : DECODING FILE EXTENSION SUCCESSFUL!!!\n\n");

	 //function call for decoding file size
	if(decode_secret_file_size(decInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR :  DECODING FILE SIZE FAILED!!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
        printf(GREEN"INFO"RESET" : DECODING FILE SIZE SUCCESSFUL!!!\n\n");
	
	 //function call for decoding file datas
	if(decode_secret_file_data(decInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : DECODING FILE DATA FAILED!!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
        printf(GREEN"INFO"RESET" : DECODING FILE DATA SUCCESSFUL!!!\n\n");
}

/* function definition for decoding magic string*/
Status decode_magic_string(char * magic_string,DecodeInfo * decInfo)
{
	
	fseek(decInfo->d_fptr_stego_image,54,SEEK_SET);
	decInfo->string = calloc(strlen(magic_string) + 1 , sizeof(char));

	//function call to decode data to image
	if(decode_image_to_data(decInfo->string,strlen(magic_string),decInfo)==e_failure)
	{
	  	return e_failure;
	}
	//printf("magic string : %s\n",decInfo->string);
	if(strcmp(decInfo->string,MAGIC_STRING)==0)
	{
		return e_success;
	}
	return e_failure;

}

/* function to decode data to image*/
Status decode_image_to_data(char * data,int size,DecodeInfo *decInfo)
{
	char buffer[8];
	for(int i=0;i<size;i++)
	{
		fread(buffer,1,8,decInfo->d_fptr_stego_image);
		if(decode_byte_from_lsb(data,buffer,size,decInfo)==e_failure)
		{
			return e_failure;
		}	
	}
	return e_success;
}

/* function to decode byte to lsb*/
Status decode_byte_from_lsb(char * data,char * buffer,int size,DecodeInfo *decInfo)
{
	static int index=0;
	for(int i = 0 ;i<8;i++)
	{
		data[index] = ((buffer[i] & 0x01) << (7-i)) | (data[index]);
		
	}
	//printf("ms : %c\n", decInfo->string[index]);
	index++;
	if (index == size) // When the entire string is decoded
    	{
        	data[index] = '\0'; // Null-terminate the string
        	index = 0; // Reset for potential future use
    	}
	return e_success;
}

/* function to decode secret_file_extn_size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
	decInfo->extn_file_size=0;

	//function call to decode size
	if(decode_size( &(decInfo-> extn_file_size),decInfo)==e_failure)
	{
		return e_failure;
	}
	//printf("decInfo-> extn_file_size : %ld\n",decInfo-> extn_file_size);
	return e_success;
}

/* function to decode size*/
Status decode_size(long * size,DecodeInfo *decInfo)
{
	char arr[32];
	fread(arr,1,32,decInfo->d_fptr_stego_image);
	for(int i=0;i<32;i++)
	{
		 *size= ((arr[i] & 0x01) << (31-i)) | *size;
        }
	return e_success;
}

/* function to decode secret_file_extn*/
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
	decInfo->extension = malloc(decInfo->extn_file_size + 1),sizeof(char);
	
       //function call to decode data to image
	if(decode_image_to_data((decInfo->extension),decInfo->extn_file_size,decInfo)==e_failure)
        {
                return e_failure;
        }
	 //printf("decInfo-> extension : %s\n",decInfo-> extension);
	 strcat(decInfo-> d_secret_fname, decInfo-> extension);
	 //printf("decInfo->  d_secret_fname : %s\n",decInfo->  d_secret_fname);
	 decInfo-> d_fptr_secret =  fopen(decInfo->d_secret_fname,"w");
	 return e_success;
}

/* function to decode secret_file_size*/
Status decode_secret_file_size(DecodeInfo *decInfo)
{
	 //function call to decode size
	if(decode_size(&(decInfo->secret_file_size),decInfo) == e_failure)
	{
		return e_failure;
	}
	//printf("decInfo->secret_file_size : %ld\n",decInfo->secret_file_size);
	return e_success;
}

/* function to decode secret_file_data*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
	decInfo -> decoded_data = calloc(decInfo->secret_file_size+1,sizeof(char));
	
	//function call to decode data to image
	if(decode_image_to_data((decInfo -> decoded_data),decInfo->secret_file_size,decInfo) == e_failure)
	{
		return e_failure;
	}
	fwrite( decInfo -> decoded_data,1,decInfo->secret_file_size,decInfo-> d_fptr_secret);
}
