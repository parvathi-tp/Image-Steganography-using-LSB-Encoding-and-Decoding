#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

typedef struct DecodeInfo
{
        /* stego image information */

        char * d_stego_image_fname; //input image file name
        FILE * d_fptr_stego_image; //input image file pointer

        /* secret file info */

        char * d_secret_fname; // secret file name
        FILE * d_fptr_secret; // secret file pointer
	long extn_file_size; // extension size
	long secret_file_size; // file size

	char * string; //magic string
	char * extension; //extension
	char *decoded_data;//decoded data

} DecodeInfo;


/* Decoding function prototype */


/* Read and validate Dncode args from argv */
Status read_and_validate_decode_args(char * argv[],DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */ 
Status open_file(DecodeInfo * decInfo);

/* Store Magic String */
Status decode_magic_string (char *magic_string,DecodeInfo *decInfo);

/* Decode function, which does the real encoding */
Status decode_image_to_data(char * data,int size,DecodeInfo *decInfo);

/* Decode a byte into LSB of image data array */
Status decode_byte_from_lsb(char * data,char * buffer,int size,DecodeInfo *decInfo);

/* Decode function, which does the real encoding */
Status decode_size(long *size , DecodeInfo *decInfo);

/* Decode secret file extenstion size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode secret file extenstion */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

#define GREEN "\033[0;32m"
#define RED   "\033[0;31m"
#define RESET "\033[0m"

#endif
