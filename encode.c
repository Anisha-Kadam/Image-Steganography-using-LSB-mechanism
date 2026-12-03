#include <stdio.h>
#include "encode.h"
#include "types.h"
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
    
    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    size_t size_secret_data;

    // Find the size of secret file data
    fseek(fptr, 0, SEEK_END);

    size_secret_data = ftell(fptr);

    rewind(fptr);

    return size_secret_data; // return secret file size
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    printf("🔍 Validating encoding arguments...\n");
    char *dot = strrchr(argv[2], '.');

    // check argv[2] is having .bmp or not
    if (dot != NULL && strcmp(dot, ".bmp") == 0)
    {
        // yes -> store the file name into encInfo -> src_image_fname = argv[2]
        printf("✅ Source image validated : %s\n", argv[2]);
        encInfo->src_image_fname = argv[2];
    }
    else
        // no - > return e_failure
        return e_failure;

    dot = strrchr(argv[3], '.');
    if (dot == NULL)
        return e_failure;

    // Check argv[3] is having extn there or not
    if (strcmp(dot, ".txt") == 0 || strcmp(dot, ".sh") == 0 || strcmp(dot, ".c") == 0)
    {
        // yes - > store the file name into encInfo -> secret_fname = argv[3]
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, dot);
        printf("✅ Secret file validated : %s\n", argv[3]);
    }
    else
        // no -> return e_failure
        return e_failure;

    // Check argv[4] is NULL or not
    if (argv[4] != NULL)
    {
        // yes -> check argv[4] is having .bmp or not
        printf("✅ Output file validated : %s\n", argv[4]);
        if (strstr(argv[4], ".bmp") != NULL)
            // yes -> store the file name into encInfo -> stego_image_fname 
            encInfo->stego_image_fname = argv[4];
        else
            // no - > return e_failure
            return e_failure;
    }
    else
    {
        // no -> store default name the encInfo -> stego_image_fname = "stego.bmp"
        printf("⚠️ Output file is not mentioned. Creating stego.bmp as default...\n");
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    printf("📁 Opening required files....\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }
    else
        printf("✅ Opened source image file: %s\n", encInfo->src_image_fname);
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }
    else
        printf("✅ Opened Secret file: %s\n", encInfo->secret_fname);
    // Stego Image file

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling

    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }
    else
        printf("✅ Opened stego image file in write mode : %s\n", encInfo->stego_image_fname);

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    printf("🔍 Checking for %s capacity to handle %s\n", encInfo->src_image_fname, encInfo->secret_fname);
    // Magic                 = 2 × 8 = 16
    // Extension size        = 4 × 8 = 32
    // Extension             = 4 × 8 = 32
    // Secret size           = 4 × 8 = 32
    // Secret data           = 9 × 8 = 72

    // encInfo -> image_capacity = call get_image_size_for_bmp(encoInfo -> fptr_src_image)
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    // encInfo -> size_secret_file = call get_file_size(encInfo -> fptr_secret)
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    // check encInfo -> image_capacity > 16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)

    if ((encInfo->image_capacity) > (16 + 32 + strlen(encInfo->extn_secret_file) * 8) + 32 + (encInfo->size_secret_file * 8))
        return e_success; // t -> return e_success;
    else
        return e_failure; // f -> return e_failure
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    printf("📁 Copying BMP Header from source to destination....\n");

    rewind(fptr_src_image); // rewind source file pointer

    char buffer[54]; // declare one character buffer of size 54

    fread(buffer, 54, 1, fptr_src_image); // read 54 bytes from source file fread()

    fwrite(buffer, 54, 1, fptr_dest_image); // write 54 bytes to dest file fwrite()

    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("🔐 Encoding magic string into image...\n");
    char buffer[8];

    for (int i = 0; i < strlen(magic_string); i++)
    {
        if(fread(buffer, 1, 8, encInfo->fptr_src_image)!=8)
        return e_failure;
        // read 8 bytes from source file
        encode_byte_to_lsb(magic_string[i], buffer);
        // call encode_byte_to_lsb(magic_string[i], buffer)
        if(fwrite(buffer, 1, 8, encInfo->fptr_stego_image)!=8)
        return e_failure;
        // write the buffer into dest file
    }
    // repeat this for strlen(magic_string) times

    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    printf("🔐 Encoding secret file extension size into image...\n");
    char buffer[32];

    if(fread(buffer, 1, 32, encInfo->fptr_src_image)!=32)
    return e_failure;
    // read 32 bytes from source file

    encode_size_to_lsb(size, buffer);
    // call encode_size_to_lsb(size, buffer)

    if(fwrite(buffer, 1, 32, encInfo->fptr_stego_image)!=32)
    return e_failure;
    // write the buffer into dest file

    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    printf("🔐 Encoding secret file extension into image...\n");
    char buffer[8];

    for (int i = 0; i < strlen(file_extn); i++)
    {
        // read 8 bytes from source file
        if(fread(buffer, 1, 8, encInfo->fptr_src_image)!=8)
        return e_failure;

        // call encode_byte_to_lsb
        encode_byte_to_lsb(file_extn[i], buffer);

        // write the buffer into dest file
        if(fwrite(buffer, 1, 8, encInfo->fptr_stego_image)!=8)
        return e_failure;
    }

    // repeat this for strlen(file_extn)

    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    printf("🔐 Encoding secret file size into image...\n");
    char buffer[32];

    // read 32 bytes from source file
    if(fread(buffer, 1, 32, encInfo->fptr_src_image)!=32)
    return e_failure;

    // call encode_size_to_lsb
    encode_size_to_lsb(file_size, buffer);

    // write the buffer into dest file
    if(fwrite(buffer, 1, 32, encInfo->fptr_stego_image)!=32)
    return e_failure;

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("🔐 Encoding secret file data into image...\n");

    // read secret data from file and store it into encInfo -> secret_data
    fread(encInfo->secret_data, encInfo->size_secret_file, 1, encInfo->fptr_secret);

    char buffer[8];

    // repeat this for size_secret_file times
    for (int i = 0; i < encInfo->size_secret_file; i++)
    {
        // read 8 bytes from source file
        if(fread(buffer, 1, 8, encInfo->fptr_src_image)!=8)
        return e_failure;

        // call encode_byte_to_lsb
        encode_byte_to_lsb(encInfo->secret_data[i], buffer);

        // write the buffer into dest file
        if(fwrite(buffer, 1, 8, encInfo->fptr_stego_image)!=8)
        return e_failure;
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    printf("📩 Copying remaining image data to output image...\n");
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1) // Read remaining bytes
    {
        fwrite(&ch, 1, 1, fptr_dest); // Write to destination
    }

    if (ftell(fptr_src) == ftell(fptr_dest)) // Check if both pointers match
    {
        return e_success;
    }

    return e_failure;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int mask = 0;
    for (int i = 0; i < 8; i++) // Repeat for 8 bits
    {
        mask = (data >> (7 - i) & 1);             // Extract MSB from data
        image_buffer[i] = image_buffer[i] & (~1); // Clear LSB of image byte
        image_buffer[i] = image_buffer[i] | mask; // Put data bit into image LSB
    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for (int i = 0; i < 32; i++)
    {
        imageBuffer[i] = (imageBuffer[i] & ~1) | ((size >> (31 - i)) & 1);
    }

    return e_success;
}
Status close_file(EncodeInfo *encInfo)
{
    fclose(encInfo->fptr_src_image);
    printf("✅ Closed source image file : %s \n", encInfo->src_image_fname);
    fclose(encInfo->fptr_secret);
    printf("✅ Closed secret file : %s \n", encInfo->secret_fname);
    fclose(encInfo->fptr_stego_image);
    printf("✅ Closed output image file : %s \n", encInfo->stego_image_fname);

    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    // check open_files is returning e_success or not
    printf("ENCODING STARTED......\n\n");
    if (open_files(encInfo) != e_success)
    {
        printf("❌ Encoding failed: Unable to open the required files.\n");
        return e_failure;
    }
    else
        printf("✅ All files opened successfully...\n\n");

    // check check_capacity is returning e_success or not
    if (check_capacity(encInfo) != e_success)
    {
        printf("❌ Encoding failed: Insufficient image capacity for secret data.\n");
        close_file(encInfo);
        return e_failure;
    }
    else
        printf("✅ Image has sufficient capacity\n\n");
    // call copy_bmp_header is returning e_success or not
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to copy BMP header.\n");
        return e_failure;
    }
    else
    {
        printf("✅ BMP header readed successfully\n\n");
    }

    // call encode_magic_string
    if (encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to encode the magic string.\n");
        return e_failure;
    }
    else
        printf("✅ Magic string encoded successfully\n\n");

    // call encode_secret_file_extn_size
    if (encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to encode the secret file extension size.\n");
        return e_failure;
    }
    else
        printf("✅ Secret file extension size encoded successfully\n\n");

    // call encode_secret_file_extn
    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to encode the secret file extension.\n");
        return e_failure;
    }
    else
        printf("✅ Secret file extension encoded successfully\n\n");

    // call encode_secret_file_size
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to encode secret file size.\n");
        return e_failure;
    }
    else
        printf("✅ Secret file size encoded successfully\n\n");

    // call encode_secret_file_data
    if (encode_secret_file_data(encInfo) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to encode secret file data.\n");
        return e_failure;
    }
    else
        printf("✅ Secret file data encoded successfully\n\n");

    // copy_remaining_img_data is returning e_success or not
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        close_file(encInfo);
        printf("❌ Encoding failed: Unable to copy remaining image data.\n");
        close_file(encInfo);
        return e_failure;
    }
    else
        printf("✅ Remaining image data copied successfully\n\n");

    if (close_file(encInfo) != e_success)
    {
        close_file(encInfo);
        printf("❌ Unable to close the files properly.\n");
        return e_failure;
    }
    else
        printf("✅ All files Closed successfully\n\n");

    return e_success;
}