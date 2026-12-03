#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"
#include "common.h"

// Store decoding information and file details
typedef struct _DecodeInfo
{
    char *output_image_fname;       // Encoded image filename
    FILE *fptr_output_image;        // Pointer to encoded image file

    char output_fname[20];          // Decoded output filename
    FILE *fptr_output_secret;       // Pointer to decoded output file

    long int exten_size;            // Secret file extension size
    long int secret_file_size;      // Original secret file size

} DecodeInfo;

// Validate command-line decoding arguments
D_Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

// Perform the complete decoding process
D_Status do_decode(DecodeInfo *decInfo);

// Open the encoded image file
D_Status open_files_decode(DecodeInfo *decInfo);

// Decode and verify the magic string
D_Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

// Extract one byte from the image LSBs
D_Status decode_lsb_to_byte(char *buffer, char *data);

// Decode the secret file extension size
D_Status decode_secret_file_extn_size(DecodeInfo *decInfo);

// Extract a size value from the image LSBs
D_Status decode_lsb_to_size(long int *data, char *buffer);

// Decode the secret file extension
D_Status decode_secret_file_extn(char *, DecodeInfo *decInfo);

// Create and open the decoded output file
D_Status open_secret_file(const char *, DecodeInfo *decInfo);

// Decode the original secret file size
D_Status decode_secret_file_size(DecodeInfo *decInfo);

// Decode and write the secret data
D_Status decode_secret_data(DecodeInfo *decInfo);

// Close all opened files
D_Status d_close_file(DecodeInfo *decInfo);

#endif