#include <stdio.h>
#include <string.h>
#include "types.h"
#include "decode.h"
#include "common.h"

// Validate decoding arguments
D_Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    printf("🔍 Validating decoding arguments...\n");

    // Validate source image extension
    if (strstr(argv[2], ".bmp") != NULL)
    {
        printf("✅ Source image validated : %s\n", argv[2]);
        decInfo->output_image_fname = argv[2];
    }
    else
        return d_failure;

    // Validate optional output filename
    if (argv[3] != NULL)
    {
        // Check that the filename has no extension
        if (strchr(argv[3], '.') == NULL)
        {
            printf("✅ Output file validated : %s\n", argv[3]);
            strcpy(decInfo->output_fname, argv[3]);
        }
        else
            return d_failure;
    }
    else
    {
        // Set the default output filename
        printf("⚠️  Output file is not mentioned. Creating output as default...\n");
        strcpy(decInfo->output_fname, "output");
    }

    return d_success;
}

// Open the encoded image file
D_Status open_files_decode(DecodeInfo *decInfo)
{
    printf("📁 Opening required files...\n");

    // Open the encoded image in binary read mode
    decInfo->fptr_output_image = fopen(decInfo->output_image_fname, "rb");

    // Check whether the image file opened successfully
    if (decInfo->fptr_output_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                decInfo->output_image_fname);

        return d_failure;
    }
    else
        printf("✅ Opened image file : %s\n", decInfo->output_image_fname);

    return d_success;
}

// Decode and verify the magic string
D_Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    printf("🔍 Decoding Magic string from image...\n");

    // Skip the BMP header
    fseek(decInfo->fptr_output_image, 54, SEEK_SET);

    char data;
    char buffer[8];

    // Extract each character from 8 image bytes
    for (int i = 0; i < strlen(magic_string); i++)
    {
        fread(buffer, sizeof(char), 8, decInfo->fptr_output_image);
        decode_lsb_to_byte(buffer, &data);

        // Verify the decoded character
        if (data != magic_string[i])
            return d_failure;
    }

    return d_success;
}

// Extract one byte from the LSBs of eight image bytes
D_Status decode_lsb_to_byte(char *buffer, char *data)
{
    unsigned char value = 0;

    // Collect the LSB of each byte
    for (int i = 0; i < 8; i++)
    {
        value = ((value << 1) | (unsigned char)buffer[i] & 1);
    }

    *data = (char)value;

    return d_success;
}

// Decode the secret file extension size
D_Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    printf("🔍 Decoding secret file extension size from image...\n");

    char buffer[32];

    // Read 32 image bytes containing the size
    if (fread(buffer, 1, 32, decInfo->fptr_output_image) != 32)
        return d_failure;

    // Convert the LSBs into the extension size
    decode_lsb_to_size(&decInfo->exten_size, buffer);

    return d_success;
}

// Extract an integer value from 32 image-byte LSBs
D_Status decode_lsb_to_size(long int *data, char *buffer)
{
    unsigned int value = 0;

    // Reconstruct the size bit by bit
    for (int i = 0; i < 32; i++)
    {
        value = ((value << 1) | (unsigned char)buffer[i] & 1);
    }

    *data = (int)value;

    return d_success;
}

// Decode the secret file extension
D_Status decode_secret_file_extn(char *exten, DecodeInfo *decInfo)
{
    printf("🔍 Decoding secret file extension from image...\n");

    char buffer[8];

    // Extract each extension character
    for (long int i = 0; i < decInfo->exten_size; i++)
    {
        // Read eight image bytes for one character
        if (fread(buffer, 1, 8, decInfo->fptr_output_image) != 8)
            return d_failure;

        decode_lsb_to_byte(buffer, &exten[i]);
    }

    // Terminate the extension string
    exten[decInfo->exten_size] = '\0';

    return d_success;
}

// Create and open the decoded output file
D_Status open_secret_file(const char *extension, DecodeInfo *decInfo)
{
    printf("📁 Opening output %s file\n", decInfo->output_fname);

    // Append the decoded file extension
    strcat(decInfo->output_fname, extension);

    // Open the output file in write mode
    decInfo->fptr_output_secret = fopen(decInfo->output_fname, "w");

    printf("✅ Opened Secret output file for writing : %s\n",
           decInfo->output_fname);

    return d_success;
}

// Decode the original secret file size
D_Status decode_secret_file_size(DecodeInfo *decInfo)
{
    printf("🔍 Decoding secret file size from image...\n");

    char buffer[32];

    // Read 32 image bytes containing the file size
    if (fread(buffer, 1, 32, decInfo->fptr_output_image) != 32)
        return d_failure;

    // Convert the LSBs into the secret file size
    decode_lsb_to_size(&decInfo->secret_file_size, buffer);

    return d_success;
}

// Decode and write the secret data
D_Status decode_secret_data(DecodeInfo *decInfo)
{
    printf("🔍 Decoding secret file data from image...\n");
    printf("📝 Writing decoded data to output file: %s\n",
           decInfo->output_fname);

    char buffer[8];
    char sec_data;

    // Extract each character from the encoded image
    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        // Read eight image bytes for one character
        fread(buffer, sizeof(char), 8, decInfo->fptr_output_image);

        // Reconstruct the original character
        decode_lsb_to_byte(buffer, &sec_data);

        // Write the character to the output file
        fprintf(decInfo->fptr_output_secret, "%c", sec_data);
    }

    return d_success;
}

// Close all opened files
D_Status d_close_file(DecodeInfo *decInfo)
{
    printf("📁 Closing all opened files...\n");

    // Close the encoded image file
    fclose(decInfo->fptr_output_image);
    printf("✅ Closed image file : %s \n", decInfo->output_image_fname);

    // Close the decoded output file
    fclose(decInfo->fptr_output_secret);
    printf("✅ Closed secret output file : %s\n", decInfo->output_fname);

    return e_success;
}

// Perform the complete decoding process
D_Status do_decode(DecodeInfo *decInfo)
{
    printf("DECODING STARTED...\n\n");

    // Open the encoded image
    if (open_files_decode(decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to open the required files.\n");
        return d_failure;
    }
    else
        printf("✅ Image file opened successfully\n\n");

    // Verify the magic string
    if (decode_magic_string(MAGIC_STRING, decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to decode the magic string.\n");
        d_close_file(decInfo);
        return d_failure;
    }
    else
        printf("✅ Magic string decoded successfully\n\n");

    // Decode the secret file extension size
    if (decode_secret_file_extn_size(decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to decode the Secret file extension size.\n");
        d_close_file(decInfo);
        return d_failure;
    }
    else
        printf("✅ Secret file extension size decoded successfully\n\n");

    // Allocate space for the decoded extension
    char extern_secret[decInfo->exten_size + 1];

    // Decode the secret file extension
    if (decode_secret_file_extn(extern_secret, decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to decode the Secret file extension.\n");
        d_close_file(decInfo);
        return d_failure;
    }
    else
        printf("✅ Secret file extension decoded successfully\n\n");

    // Create the output file using the decoded extension
    if (open_secret_file(extern_secret, decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to open the secret file\n");
        d_close_file(decInfo);
        return d_failure;
    }
    else
        printf("✅ Secret output file created successfully\n\n");

    // Decode the original secret file size
    if (decode_secret_file_size(decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to decode the Secret file size.\n");
        d_close_file(decInfo);
        return d_failure;
    }
    else
        printf("✅ Secret file size decoded successfully\n\n");

    // Decode the secret data into the output file
    if (decode_secret_data(decInfo) != d_success)
    {
        printf("❌ Decoding failed: Unable to decode the Secret file data.\n");
        d_close_file(decInfo);
        return d_failure;
    }
    else
        printf("✅ Secret file data decoded successfully\n\n");

    // Close files after successful decoding
    d_close_file(decInfo);

    return d_success;
}