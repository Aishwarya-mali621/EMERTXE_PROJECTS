#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "edit.h"

Status_e val_edit_args(char *argv[], Fileinfo *fileInfo)
{
    if (strcmp(strchr(argv[4], '.'), ".mp3") == 0)
    {
        fileInfo->tag_change = argv[3];

        if (strcmp(argv[2], "-t") == 0)
            fileInfo->tag = "TIT2"; //Title
        else if (strcmp(argv[2], "-a") == 0)
            fileInfo->tag = "TPE1"; //Artist
        else if (strcmp(argv[2], "-A") == 0)
            fileInfo->tag = "TALB";//Album
        else if (strcmp(argv[2], "-y") == 0)
            fileInfo->tag = "TYER";//Year
        else if (strcmp(argv[2], "-c") == 0)
            fileInfo->tag = "TCON";//Genre
        else if (strcmp(argv[2], "-C") == 0)
            fileInfo->tag = "COMM";//Comment
        else
            return e_Failure;

        fileInfo->mp3_fname = argv[4];

        // 1 byte encoding + actual string
        fileInfo->tag_size = strlen(argv[3]) + 1;

        return e_Success;
    }

    return e_Failure;
}


Status_e open_file_edit(Fileinfo *fileInfo)
{
    // Open original MP3 file 
    fileInfo->mp3_file = fopen(fileInfo->mp3_fname, "rb");

    if (fileInfo->mp3_file == NULL)
    {
        perror("MP3 file open failed");
        return e_Failure;
    }

    //Open temporary MP3 file
    fileInfo->temp_mp3 = fopen("temp_edit.mp3", "wb");

    if (fileInfo->temp_mp3 == NULL)
    {
        perror("Temp file open failed");
        fclose(fileInfo->mp3_file);
        return e_Failure;
    }

    return e_Success;
}


// Read 4-byte frame ID 
Status_e read_tags(char *frame_id, Fileinfo *fileInfo)
{
    if (fread(frame_id, 1, 4, fileInfo->mp3_file) != 4)
        return e_Failure;

    frame_id[4] = '\0';

    return e_Success;
}


// Read 4-byte frame size
Status_e read_e_size(Fileinfo *fileInfo)
{
    long int file_position = ftell(fileInfo->mp3_file);

    fread(&fileInfo->size, 4, 1, fileInfo->mp3_file);

    // Store frame size temporarily 
    unsigned int frame_size = fileInfo->size;

    // Access frame size byte by byte 
    unsigned char *size_ptr = (unsigned char *)&frame_size;

    //Convert big-endian to little-endian
    for(int i = 0; i < 2; i++)
    {
        char temp = size_ptr[i];
        size_ptr[i] = size_ptr[4-i-1];
        size_ptr[4-1-i] = temp;
    }

    fileInfo->size = frame_size;

    return e_Success;
}


Status_e edit_file(Fileinfo *fileInfo)
{
    int res;
    res = open_file_edit(fileInfo);

    if (res == e_Failure)
    {
        printf("File opening failed\n");
        return e_Failure;
    }

    char id3_header[10];   // ID3 header

    fread(id3_header, 10, 1, fileInfo->mp3_file);
    fwrite(id3_header, 10, 1, fileInfo->temp_mp3);

    char frame_id[5]; // Frame ID

    
    int i = 0;// Frame counting

    while (i < 6)
    {
        res = read_tags(frame_id, fileInfo); // Read frame ID

        if (res == e_Failure)
        {
            printf("Reading tag failed\n");
            return e_Failure;
        }

        // Read frame size 
        res = read_e_size(fileInfo);

        if (res == e_Failure)
        {
            printf("Reading size failed\n");
            return e_Failure;
        }

        /* Check whether this is the frame to edit */
        if (strcmp(fileInfo -> tag, frame_id) == 0)
        {
            fwrite(frame_id, 4, 1, fileInfo -> temp_mp3);//Write frame ID

            unsigned int frame_size = fileInfo -> tag_size; //Store new frame size

            unsigned char *size_ptr = (unsigned char *)&frame_size; // Access frame size byte by byte

            /* Convert size to big-endian */
            for (int j = 0; j < 2; j++)
            {
                char temp = size_ptr[j];
                size_ptr[j] = size_ptr[3 - j];
                size_ptr[3 - j] = temp;
            }

            fwrite(&frame_size, 4, 1, fileInfo -> temp_mp3);   // Write new frame size
            
            char frame_flags[2]; // Frame flags

            fread(frame_flags, 2, 1, fileInfo -> mp3_file);// Read old flags
            
            fwrite(frame_flags, 2, 1, fileInfo -> temp_mp3);// Write flags

            fputc('\0', fileInfo -> temp_mp3); // Encoding byte

            // Write new tag value 
            fwrite(fileInfo -> tag_change, strlen(fileInfo -> tag_change), 1, fileInfo->temp_mp3);

            fseek(fileInfo -> mp3_file, fileInfo -> size, SEEK_CUR);// Skip old frame data
        }
        else
        {
            fwrite(frame_id, 4, 1, fileInfo -> temp_mp3);// Write original frame ID 

            unsigned int frame_size = fileInfo -> size; // Store original frame size 

            //Access frame size byte by byte 
            unsigned char *size_ptr = (unsigned char *)&frame_size;

            /* Convert size to big-endian */
            for (int j = 0; j < 2; j++)
            {
                char temp = size_ptr[j];
                size_ptr[j] = size_ptr[3 - j];
                size_ptr[3 - j] = temp;
            }

            fwrite(&frame_size, 4, 1, fileInfo->temp_mp3);  //Write original frame size 

            char *frame_flags = malloc(2);// Allocate memory for frame flags 

            fread(frame_flags, 2, 1, fileInfo->mp3_file);// Read original flags 

            fwrite(frame_flags, 2, 1, fileInfo->temp_mp3); // Write original flags 

            free(frame_flags);

            // Copy original frame data 
            if (fileInfo->size > 0)
            {
                
                char *frame_data = malloc(fileInfo->size);// Allocate memory for frame data
 
                fread(frame_data, fileInfo->size, 1, fileInfo->mp3_file); // Read frame data

                fwrite(frame_data, fileInfo->size, 1, fileInfo->temp_mp3);  // Write frame data 
                free(frame_data);
            }
        }

        i++;
    }

    char audio_buffer[8192];// Buffer for remaining MP3 audio 

    size_t bytes_read;// Number of bytes read 

    //Copy remaining audio data
    while ((bytes_read = fread(audio_buffer, 1, sizeof(audio_buffer), fileInfo->mp3_file)) > 0)
    {
        fwrite(audio_buffer, 1, bytes_read, fileInfo->temp_mp3);
    }

    fclose(fileInfo->mp3_file);
    fclose(fileInfo->temp_mp3);

    //Delete original file
    if (remove(fileInfo->mp3_fname) != 0)
    {
        perror("delete failed");
        return e_Failure;
    }

    if (rename("temp_edit.mp3", fileInfo->mp3_fname) != 0)// Rename temporary file
    {
        perror("rename failed");
        return e_Failure;
    }

    return e_Success;
}

