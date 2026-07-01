#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
int main(int argc , char * argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
   // uint img_size;
 /*  char arr[55];
   FILE * fp = fopen("beautiful.bmp","r");
   fread(arr,55,1,fp);
   printf("%X\n",arr[0]);
   printf("%X\n",arr[53]);
   printf("%X\n",arr[54]);
*/
    if(check_operation_type(argv) == e_encode)
    {
	    printf("--------------------------------------------------------------\n\n");
	    printf(GREEN"INFO"RESET" : SELECTED ENCODING!!!\n\n");
		
	    if(argc >= 4)
	    {
	    	if( read_and_validate_encode_args(argv, &encInfo) == e_failure)
	    	{
			     printf("--------------------------------------------------------------\n\n");
			    printf(RED"ERROR"RESET" : READ AND VALIDATE FAILED!!!\n\n");
	    	}
	   	 else
	    	{
			    printf("--------------------------------------------------------------\n\n");
		            printf(GREEN"INFO"RESET" : READ AND VALIDATE SUUCESSFUL!!!\n\n");
			    //printf("INFO : DO ENCODING\n\n");
			    if(do_encoding(&encInfo) == e_failure)
			    {
				    printf("--------------------------------------------------------------\n\n");
				    printf(RED"ERROR"RESET" : DO ENCODING FAILED!!!\n\n");
				    return 0;
			    }
			    else
			    {
				    printf("--------------------------------------------------------------\n\n");
				    printf(GREEN"INFO"RESET" : ENODING SUCCESSFUL !!!\n\n");
				     printf("--------------------------------------------------------------\n\n");
			    }
	    	}
	    }
	    else
	    {
		    printf("--------------------------------------------------------------\n\n");
		    printf(RED"ERROR"RESET" : INSUFFICIENT ARGUMENTS !!\n");
	    }
    }
    else if(check_operation_type(argv) == e_decode)
    {
	     printf("--------------------------------------------------------------\n\n");
	     printf(GREEN"INFO"RESET" : SELECTED DECODING!!!\n\n");
	
             if(argc >= 3)
             {
                     if(read_and_validate_decode_args(argv,&decInfo)== e_failure)
                     {
			        printf("--------------------------------------------------------------\n\n");
                                printf(RED"ERROR"RESET" : READ AND VALIDATE FAILED!!!\n\n");
                                return e_failure;
                     }
		     printf("--------------------------------------------------------------\n\n");
                     printf(GREEN"INFO"RESET" : READ AND VALIDATE SUCCESSFUL!!!\n\n");
                     if(do_decoding(&decInfo) == e_failure )
                     {
			     printf("--------------------------------------------------------------\n\n");
                             printf(RED"ERROR"RESET" : DECODING FAILED !!\n\n");
                             return 0;
                     }
                     else
                     {
			     printf("--------------------------------------------------------------\n\n");
                             printf(GREEN"INFO"RESET" : DECODING SUCCESS !!!\n\n");
			     printf("--------------------------------------------------------------\n\n");
                     }
             }
             else
             {
		    printf("--------------------------------------------------------------\n\n");
                    printf(RED"ERROR"RESET" : INSUFFICIENT ARGUMENTS !!\n\n");
             }

    }
    else
    {
	     printf("--------------------------------------------------------------\n\n");
	     printf(RED"ERROR"RESET" : UNSUPPORTED!!!\n\n");
	      printf("--------------------------------------------------------------\n\n");
    }
    return 0;
}

OperationType check_operation_type(char *argv[])
{
	if((strcmp(argv[1],"-e"))==0)
	{
		return e_encode;
	}
	else if((strcmp(argv[1],"-d"))==0)
        {
                return e_decode;
        }
	else
        {
                return e_unsupported;
        }
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char signature[2];
    FILE * fp = fopen(argv[2],"rb");
    
    if (fp == NULL)
    {
        //perror("Error opening BMP file");
        return e_failure;
    }

    fread(signature , sizeof(char),2,fp);
    fclose(fp);

    if(signature[0] == 0x42 && signature[1] == 0x4d)
    {

	    encInfo->src_image_fname = malloc(strlen(argv[2])+1);
            strcpy(encInfo -> src_image_fname , argv[2]);
	    //printf("encInfo ->  src_image_fname : %s\n",encInfo ->  src_image_fname);

	    encInfo->secret_fname = malloc(strlen(argv[3])+1);
	    strcpy(encInfo -> secret_fname , argv[3]);
	    //printf("encInfo -> secret_fname : %s\n",encInfo -> secret_fname);

	    strcpy((encInfo -> extn_secret_file),strrchr(argv[3],'.'));

	   if(argv[4] != NULL) 
	   {
    		   char * extn = strrchr(argv[4],'.');
		   //printf("Extension of output file: %s\n",extn);
		   if(extn && (strcmp(extn ,".bmp")==0))
		   {
			   encInfo->stego_image_fname = malloc(strlen(argv[4])+1);
			   strcpy((encInfo -> stego_image_fname),argv[4]);
			   //printf("encInfo -> stego_image_fname : %s\n",encInfo -> stego_image_fname);
		   }
		   else
		   {
			   printf("--------------------------------------------------------------\n");
			   printf("THE EXTENSION IS NOT .bmp \n");
			   return  e_failure;
		   }
	   }
	   else
	   {
	      	    encInfo->stego_image_fname = malloc(10);
		    strcpy((encInfo -> stego_image_fname),"stego.bmp");
	   }
	    return e_success;
    }
    else
    {
	    printf("--------------------------------------------------------------\n");
	    printf("ERROR : Invalid BMP file format\n");
	    return e_failure;
    }
}

Status read_and_validate_decode_args(char * argv[], DecodeInfo *decInfo)
{
        char signature[2];
        FILE * fp = fopen(argv[2],"rb");
        if(fp == NULL)
        {
                 //perror("Error opening BMP file");
                 return e_failure;
        }

       fread(signature , sizeof(char),2,fp);
       fclose(fp);

       if(signature[0] == 0x42 && signature[1] == 0x4d)
       {
               decInfo -> d_stego_image_fname = malloc(strlen(argv[2])+1);
               strcpy(decInfo -> d_stego_image_fname,argv[2]);
               //printf(" decInfo -> d_stego_image_fname : %s\n", decInfo -> d_stego_image_fname);

               if(argv[3] != NULL)
               {
                        decInfo -> d_secret_fname = malloc(strlen(argv[3])+ 1);
                        strcpy(decInfo -> d_secret_fname,argv[3]);
                        //printf("decInfo -> d_secret_fname,argv[3] : %s\n",decInfo -> d_secret_fname);
               }
               else
               {

		        decInfo -> d_secret_fname =malloc(7);
                        strcpy(decInfo -> d_secret_fname,"output");
               }

       }
       else
       {
	       printf("--------------------------------------------------------------\n");
	       printf("ERROR : INPUT FILE IS NOT .bmp file !!!\n");
	       return e_failure;
       }
       return e_success;
}
