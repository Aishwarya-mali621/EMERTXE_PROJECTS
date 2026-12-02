/*
Name        : Aishwarya Sanjay Mali
Date        : 09-10-2026
Project     : MP3 Tag Reader & Editor
Description : MP3 Tag Reader & Editor is a command-line application developed in the C programming language that allows users to view and modify ID3 tags of MP3 files.
              The application supports reading metadata fields such as Title, Artist, Album, Year, and Genre, and enables users to update these tags with new information through command-line options.
              This project demonstrates important C programming concepts including file handling, binary file operations, string manipulation, dynamic memory management, and modular programming.
              It provides an efficient and user-friendly way to manage MP3 metadata while showcasing practical applications of systems programming concepts.
*/

#include <stdio.h>
#include "common.h"
#include "view.h"
#include "edit.h"


Status_op check_operation(char *op)// Check which operation the user selected
{
    
    if (strcmp(op, "-v") == 0) // View option
        return op_view;

    else if (strcmp(op, "-e") == 0)  // Edit option
        return op_edit;
    else                     // Invalid option
        return op_help;
}


int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("ERROR: Invalid Arguments\n");
        return 1;
    }
    // Check whether user selected view or edit operation
    int ret = check_operation(argv[1]);

    // Structure to store MP3 file information
    Fileinfo fileInfo;

    if (ret == op_view)
    {
       
        if (argc < 3) 
        {
            printf("ERROR: Invalid Arguments\n");
            return 1;
        }

        ret = validate_file(argv[2], &fileInfo); // Validate input file

        if (ret == op_Failure)
        {
            printf("ERROR: Invalid Arguments\n");
            return 1;
        }

        printf("Arguments are validated successfully\n");

       
        ret = view_file(&fileInfo); // Read and display MP3 tags

        if (ret == v_Failure)
        {
            printf("ERROR: View file failed\n");
            return 1;
        }

        printf("View file successful\n");
    }
    // Edit operation
    else if (ret == op_edit)
    {
        
        if (argc < 5)//Required arguments 
        {
            printf("ERROR: Invalid Arguments\n");
            return 1;
        }

       
        ret = val_edit_args(argv, &fileInfo); // Validate edit arguments

        if (ret == e_Failure)
        {
            printf("ERROR: Invalid Arguments\n");
            return 1;
        }

        printf("Arguments are validated successfully\n");

        // Edit the selected tag
        ret = edit_file(&fileInfo);

        if (ret == e_Failure)
        {
            printf("ERROR: Edit file failed\n");
            return 1;
        }

        printf("File Edited successfully\n");
    }

    
    else // Invalid option entered
    {
        printf("---------------------ERROR MESSAGE--------------------------\n");

        printf("\nERROR : a.out : Invalid arguments\n");

        // Display usage instructions
        printf("USAGE :\n");
        printf("To view : ./a.out -v <mp3_file>\n");
        printf("To edit : ./a.out -e -t/-a/-A/-y/-c/-C <tag_content> <mp3_file>\n");
        // Display tag options
        printf("Tag shortcuts for editing:\n");
        printf("-t  →  TIT2  →  Title\n");
        printf("-a  →  TPE1  →  Artist\n");
        printf("-A  →  TALB  →  Album\n");
        printf("-y  →  TYER  →  Year\n");
        printf("-c  →  TCON  →  Genre\n");
        printf("-C  →  COMM  →  Comment\n");
        printf("\n------------------------------------------------------------\n");
        return 1;
    }

    return 0;
}


