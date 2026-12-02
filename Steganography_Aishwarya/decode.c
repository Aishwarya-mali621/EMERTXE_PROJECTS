#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "common.h"

#define BMP_HEADER_SIZE 54  // Size of the BMP image header

// Validate command-line arguments for decoding
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Check whether the input image has a .bmp extension
    if(argv[2] == NULL || strstr(argv[2], ".bmp") == NULL)
    {
        return e_failure;
    }

    // Store the stego image filename
    decInfo->stego_image_fname = argv[2];

    // Initialize the output filename as an empty string
    decInfo->output_fname[0] = '\0';

    // Check whether the output filename is provided
    if(argv[3] != NULL)
    {
        // Check whether the filename fits in the array
        if(strlen(argv[3]) >= sizeof(decInfo->output_fname))
            return e_failure;

        // Copy the output filename
        strcpy(decInfo->output_fname, argv[3]);
    }

    // Initialize file pointers to NULL
    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_output = NULL;

    return e_success;
}

// Open the stego image in read-binary mode
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    // Check whether the image opened successfully
    if(decInfo->fptr_stego_image == NULL)
    {
        return e_failure;
    }

    return e_success;
}

// Decode one byte from the LSBs of 8 image bytes
char decode_byte_from_lsb(char *image_buffer)
{
    unsigned char data = 0;

    // Extract each LSB and place it in the corresponding bit position
    for (int i = 0; i < 8; i++)
    {
        data |= ((unsigned char)image_buffer[i] & 1U) << i;
    }

    return (char)data;  // Return the decoded character
}

// Decode a 32-bit size value from 32 image bytes
unsigned int decode_size_from_lsb(char *image_buffer)
{
    unsigned int size = 0;

    // Extract 32 LSBs and combine them to reconstruct the size
    for (int i = 0; i < 32; i++)
    {
        size |= ((unsigned int)((unsigned char)image_buffer[i] & 1U))
                << i;
    }

    return size;  // Return the decoded size
}

// Decode and verify the magic string
Status decode_magic_string(DecodeInfo *decInfo)
{
    char buffer[8];
    char magic[sizeof(MAGIC_STRING)];

    // Read and decode each character of the magic string
    for (int i = 0; i < (int)strlen(MAGIC_STRING); i++)
    {
        // Read 8 image bytes for one character
        if (fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;

        // Decode the character from the image bytes
        magic[i] = decode_byte_from_lsb(buffer);
    }

    // Add the null character to terminate the string
    magic[strlen(MAGIC_STRING)] = '\0';

    // Compare the decoded string with the original magic string
    if (strcmp(magic, MAGIC_STRING) == 0)
    {
        printf("Magic string verified successfully\n");
        return e_success;
    }

    return e_failure;  // Magic string does not match
}

// Decode the size of the secret file extension
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];

    // Read 32 image bytes containing the extension size
    if (fread(buffer, 1, 32, decInfo->fptr_stego_image) != 32)
        return e_failure;

    // Reconstruct the extension size from the LSBs
    decInfo->extn_size = (int)decode_size_from_lsb(buffer);

    // Validate the extension size against the array capacity
    if (decInfo->extn_size <= 0 ||
        decInfo->extn_size >= (int)sizeof(decInfo->extn_secret_file))
    {
        return e_failure;
    }

    return e_success;
}

// Decode the secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];

    // Decode each character of the file extension
    for (int i = 0; i < decInfo->extn_size; i++)
    {
        // Read 8 image bytes for one extension character
        if (fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;

        // Store the decoded extension character
        decInfo->extn_secret_file[i] =
            decode_byte_from_lsb(buffer);
    }

    // Terminate the extension string
    decInfo->extn_secret_file[decInfo->extn_size] = '\0';

    return e_success;
}

// Decode the size of the secret file
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];

    // Read 32 image bytes containing the secret file size
    if (fread(buffer, 1, 32, decInfo->fptr_stego_image) != 32)
        return e_failure;

    // Reconstruct the original secret file size
    decInfo->size_secret_file =
        (long)decode_size_from_lsb(buffer);

    return e_success;
}

// Decode the secret file data and write it to the output file
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];

    // Create the output file in write-binary mode
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    // Check whether the output file opened successfully
    if (decInfo->fptr_output == NULL)
        return e_failure;

    // Decode each byte of the secret file
    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        // Read 8 image bytes to reconstruct one secret byte
        if (fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;

        // Decode one character or byte from the image
        char ch = decode_byte_from_lsb(buffer);

        // Write the decoded byte into the output file
        if (fwrite(&ch, 1, 1, decInfo->fptr_output) != 1)
            return e_failure;
    }

    return e_success;
}

// Perform the complete decoding process
Status do_decoding(DecodeInfo *decInfo)
{
    // Open the stego image
    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    // Skip the 54-byte BMP header to reach the encoded data
    if (fseek(decInfo->fptr_stego_image, BMP_HEADER_SIZE, SEEK_SET) != 0)
        return e_failure;

    // Verify the magic string before decoding the secret data
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("Error: Magic string does not match\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    // Decode the secret file extension size
    if (decode_secret_file_extn_size(decInfo) == e_failure)
        goto error;

    // Decode the secret file extension
    if (decode_secret_file_extn(decInfo) == e_failure)
        goto error;

    // Generate a default output filename if none was provided
    if (decInfo->output_fname[0] == '\0')
    {
        // Combine "decoded" with the original file extension
        if (snprintf(decInfo->output_fname,
                     sizeof(decInfo->output_fname),
                     "decoded%s",
                     decInfo->extn_secret_file)
            >= (int)sizeof(decInfo->output_fname))
        {
            goto error;
        }
    }

    // Decode the original secret file size
    if (decode_secret_file_size(decInfo) == e_failure)
        goto error;

    // Decode and save the secret file data
    if (decode_secret_file_data(decInfo) == e_failure)
        goto error;

    // Close both files after successful decoding
    fclose(decInfo->fptr_output);
    fclose(decInfo->fptr_stego_image);

    // Display the recovered filename
    printf("Recovered file: %s\n", decInfo->output_fname);

    return e_success;

// Handle errors and close any opened files
error:
    if (decInfo->fptr_output != NULL)
        fclose(decInfo->fptr_output);

    fclose(decInfo->fptr_stego_image);

    return e_failure;
}