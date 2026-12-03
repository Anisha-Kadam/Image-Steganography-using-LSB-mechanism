/*
Name        : Anisha Anil Kadam
Student ID  : 26018c_075
Start Date  : 20th Oct 2026
End Date    : 30th Oct 2026
*/

#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *);
D_Status print_message(char view, DecodeInfo *decInfo);

int main(int argc, char *argv[]) // .aout -e <source_file> <secret_data_file> <optional>
{
    // check check_operation_type is returning e_encode or not
    if (check_operation_type(argv[1]) == e_encode)
    {
        EncodeInfo encInfo;
        if (argc < 4 || argc > 5)
        {
            printf("📌 Usage:\nTo encode : ./a.out -e <source_file.bmp> <secret_data_file.txt|.c|.sh> <optional/ output.bmp>");
            printf("\nTo decode : ./a.out -d <output.bmp> <optional/ output_file>");
            return failure;
        }
        // check read_and_validate_encode_args is returning e_success or e_failure
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("✅ All encode arguments validation successfully done!\n\n");
            // check do_encoding is returning e_success or e_failure
            if (do_encoding(&encInfo) == e_success)
            {
                printf("✅ Secret data encoded into the image successfully!\n");
                printf("✅ ENCODING COMPLETED - FILE READY FOR DELIVERY ✅\n\n");
                return e_success;
            }
            else
            {
                printf("❌ ENCODING FAILED - FILE NOT READY FOR DELIVERY ❌\n\n");
                return e_failure;
            }
        }
        else
        {
            //  failure -> print error msg and stop
            printf("❌ Encoding argument validation failed\n");
            return e_failure;
        }
    }
    else if (check_operation_type(argv[1]) == e_decode)
    {
        DecodeInfo decInfo;
        // Validate argument count
        if (argc < 3 || argc > 4)
        {
            printf("📌 Usage:\nTo encode : ./a.out -e <source_file.bmp> <secret_data_file.txt|.c|.sh> <optional/ output.bmp>");
            printf("\nTo decode : ./a.out -d <output.bmp> <optional/ output_file>");
            return failure;
        }
        // Validate decoding arguments
        if (read_and_validate_decode_args(argv, &decInfo) == d_success)
        {
            printf("✅ All decode arguments validation successfully done\n\n");
            // Perform decoding
            if (do_decode(&decInfo) == d_success)
            {
                // success -> print success msg and stop
                printf("\n🧠 Hidden data successfully extracted from the image!\n");
                printf("✅ DECODING COMPLETED - DATA RECOVERED SUCCESSFULLY ✅\n");
                printf("--------------------------------------------------------------------\n");

                char view;
                // Ask whether to display decoded data
                printf("📢 Do you want to view the decoded message?\n");

                do
                {
                    printf("Press (y/n): ");
                    scanf(" %c", &view);

                    if (print_message(view, &decInfo) == d_success)
                    {
                        printf("Decoded message displayed successfully.\n\n");
                    }

                    else if (view == 'n' || view == 'N')
                    {
                        printf("Decoded message display skipped...\n\n");
                    }
                    else
                    {
                        // Handle invalid choice
                        printf("Invalid choice.\nEnter y or n.\n\n");
                    }
                } while (view != 'y' && view != 'Y' && view != 'n' && view != 'N');

                return d_success;
            }
            else
            {
                // Handle decoding failure
                printf("\n❌ ERROR: Decoding failed! Unable to extract hidden data from the image.\n");
                return e_failure;
            }
        }
        else{
            printf("❌ Decoding argument validation failed\n");
            return d_failure;
        }
    }
    else if (check_operation_type(argv[1]) == e_unsupported)
    {
        // Display usage for invalid operation
        printf("📌 Usage:\nTo encode : ./a.out -e <source_file.bmp> <secret_data_file.txt|.c|.sh> <optional/ output.bmp>");
        printf("\nTo decode : ./a.out -d <output.bmp> <optional/ output_file>\n\n");
        return failure;
    }

    return success;
}

OperationType check_operation_type(char *symbol)
{
    // check symbol is -e or not
    //  yes -> return e_encode
    if (strstr(symbol, "-e") != NULL)
        return e_encode;

    // check symbol is -d or not
    // yes -> return e_decode
    else if (strstr(symbol, "-d") != NULL)
        return e_decode;

    return e_unsupported;
    // return e_unsupported
}

D_Status print_message(char view, DecodeInfo *decInfo)
{
    // Open and display message only when requested
    if (view == 'y' || view == 'Y')
    {
        FILE *fp = fopen(decInfo->output_fname, "r");

        if (fp == NULL)
        {
            printf("❌ ERROR: Unable to open decoded message file.\n");
            return d_failure;
        }

        int ch;

        printf("\n📄 Decoded message:\n");

        // Read and print file contents
        while ((ch = fgetc(fp)) != EOF)
        {
            putchar(ch);
        }

        printf("\n");
        // Close decoded message file
        fclose(fp);
        printf("Closed secret file : %s\n", decInfo->output_fname);

        return d_success;
    }
}
