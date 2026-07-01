#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "common.h"
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

    //printf("total image size : %d\n", width * height * 3);
    // Return image capacity
    rewind(fptr_image);
    return width * height * 3;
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
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname,"r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

/* function to perform encoding */
Status do_encoding(EncodeInfo *encInfo)
{
	//function call for opening files
	if(open_files(encInfo) == e_failure)
	{	
	 	printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : OPEN FILE FAILED !!!\n\n");
		return e_failure;
	}
 	printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : FILE OPENED SUCCESFULLY !!!\n\n");

	//function call for checking capacity
	if(check_capacity(encInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : CHECK CAPACITY FAILED !!!\n\n");
		return e_failure;
	}
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : CAPACITY CHECK SUCCESS!!!\n\n");

	//function call for copying header files
	if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : COPYING OF BMP HEADER FAILED !!!\n\n");
		return e_failure;
	}
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : COPYING OF BMP HEADER SUCCESS !!!\n\n");

	//function call for encoding magic string
	if(encode_magic_string(MAGIC_STRING,encInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : ENCODING OF MAGIC STRING FAILED !!!\n\n");
		return e_failure;
	}
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : ENCODING OF MAGIC STRING SUCCESS !!!\n\n");
	
	//function call for encoding secret file extension size
	if(encode_secret_file_extn_size(encInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : ENCODING OF SECRET FILE EXTENSION SIZE FAILED !!!\n\n");
                return e_failure;
	}
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : ENCODING OF SECRET FILE EXTENSION SIZE SUCCESS !!!\n\n");

	 //function callc for encoding secret file extension
	if(encode_secret_file_extn(encInfo -> extn_secret_file,encInfo) == e_failure )
	{
		 printf("--------------------------------------------------------------\n\n");
                printf(RED"ERROR"RESET" : ENCODING OF SECRET FILE EXTENSION FAILED !!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : ENCODING OF SECRET FILE EXTENSION SUCCESS !!!\n\n");

	//finding the file size
	encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
	
	 //function call for encoding file size
	if(encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : ENCODING OF SECRET FILE SIZE FAILED !!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : ENCODING OF SECRET FILE SIZE SUCCESS !!!\n\n");

	 //function call for encoding file datas
	if(encode_secret_file_data(encInfo)==e_failure)
	{
		 printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : ENCODING OF SECRET FILE DATA FAILED !!!\n\n");
                return e_failure;
        }
	 printf("--------------------------------------------------------------\n\n");
	 printf(GREEN"INFO"RESET" : ENCODING OF SECRET FILE DATA SUCCESS !!!\n\n");
 	 
	 //function call for copying remaining image data
	 if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
	 {
		  printf("--------------------------------------------------------------\n\n");
		printf(RED"ERROR"RESET" : COPYING REMAINING IMAGE DATA FAILED !!!\n\n");
                return e_failure;
        }
	  printf("--------------------------------------------------------------\n\n");
	printf(GREEN"INFO"RESET" : COPYING REMAINING IMAGE DATA SUCCESS !!!\n\n");
	return e_success;
}

/* funcion definition for checking capacity */
Status check_capacity(EncodeInfo *encInfo)
{
	fseek(encInfo->fptr_secret,0,SEEK_END);
	encInfo -> image_capacity = (strlen(MAGIC_STRING) * 8) + 32 + (strlen(encInfo->extn_secret_file) * 8) + 32 +
	       	( ftell(encInfo->fptr_secret) * 8) + 54;
        //printf("\nmagic string length : %ld\n",strlen(MAGIC_STRING));
	//printf("secret file extension size : %ld\n",strlen(encInfo->extn_secret_file));
	//printf("secret file size : %ld\n",ftell(encInfo->fptr_secret));
	//printf("capacity = %ld\n",capacity);
	
	//checking the capacity is less than size of source image file
	if(encInfo -> image_capacity <= get_image_size_for_bmp(encInfo->fptr_src_image))
	{
		return e_success;
	}
	else
	{
		return e_failure;
	}
}

/* function for getting file size */
uint get_file_size(FILE *fptr)
{
	 fseek(fptr,0,SEEK_END);
	 uint ret = ftell(fptr);
	 rewind(fptr);
	 return ret;
}

/* function for copying header*/
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
        
	char buffer[54];
	if(fptr_src_image == NULL || fptr_dest_image == NULL)
	{
		return e_failure;
	}

	fread(buffer,1,54,fptr_src_image);
	
	fwrite(buffer,1,54,fptr_dest_image);

	return e_success;
}
	
/* function definition for encoding magic string*/
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{

	//function call to encode data to image
if(encode_data_to_image((char *)magic_string,strlen(MAGIC_STRING),encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
	{
		return e_failure;
	}
	return e_success;
}

/* function to encode data to image*/
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{

	char image_buffer[8];
	for(int i=0;i<size;i++)
	{
		fread(image_buffer,1,8,fptr_src_image);

		//function call to encode byte to lsb
		if(encode_byte_to_lsb(data[i],image_buffer) == e_failure)
		{
			return e_failure;
		}
		fwrite(image_buffer,1,8,fptr_stego_image);
		//printf("%dth byte encode\n",i+1);
	}
	return e_success;	
}

/* function to encode byte to lsb*/
Status encode_byte_to_lsb(char data, char *image_buffer)
{
	if(image_buffer == NULL)
	{
		return e_failure;
	}

	for(int i=7;i>=0;i--)
	{
		image_buffer[7-i] = (((data >> i) & 0x01 ) | (image_buffer[7-i] & 0xFE ));
	}
	return e_success;
}
		
/* function to encode secret_file_extn_size*/
Status encode_secret_file_extn_size (EncodeInfo *encInfo)
{
	//function call to encode size
	if(encode_size(strlen(encInfo->extn_secret_file),encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
	{
		return e_failure;
	}
	return e_success;
}

/* function to encode size*/
Status encode_size(long size_data,FILE *fptr_src_image, FILE *fptr_stego_image)
{
	char size_buffer[32];
	fread(size_buffer,1,32,fptr_src_image);
	for(int i=31;i>=0;i--)
        {
                size_buffer[31-i] = (((size_data >> i) & 0x01 ) | (size_buffer[31-i] & 0xFE ));
        }
	fwrite(size_buffer,1,32,fptr_stego_image);
	return e_success;
}

/* function to encode secret_file_extn*/
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
	 //function call to encode data to image
	if(encode_data_to_image((char *)file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
        {
                return e_failure;
        }
        return e_success;
}

/* function to encode secret_file_size*/
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
	//function call to encode size
	if(encode_size(file_size,encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure) 
        {
                return e_failure;
        }
        return e_success;
}

/* function to encode secret_file_data*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
        char file_data[encInfo->size_secret_file + 1 ];
        fread(file_data,1,encInfo->size_secret_file,encInfo->fptr_secret);	

	 //function call to encode data to image
if(encode_data_to_image(file_data,encInfo->size_secret_file,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
        {
                return e_failure;
        }
        return e_success;
}

/* function to copy_remaining_image_data*/
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{

	char ch;
	while(fread(&ch,1,1,fptr_src) > 0)
	{
		fwrite(&ch,sizeof(char),1,fptr_dest);
	}
	
	if (ferror(fptr_src)) 
	{
        	return e_failure;  // If there's an error during reading
    	}
	return e_success;
}
