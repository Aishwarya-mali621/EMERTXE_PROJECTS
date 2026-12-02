/*
 Name        : Aishwarya Sanjay Mali 
 Date        : 19-10-2026
 Description :  Developed a Lexical Analyzer using C programming to analyze source code and classify tokens such as keywords, 
                identifiers, operators, symbols, numeric constants, float constants, character constants, and string literals. 
                The project reads a C source file and identifies different tokens based on predefined rules. It also performs 
                basic error checking for invalid numeric and float constants, unmatched brackets, and unterminated character or 
                string literals. The project uses functions, structures, pointers, and file handling to organize the analysis. 
                This project helped me understand the lexical analysis phase of compiler design and improve my C programming skills.

                */
#include<stdio.h>
#include "lexical.h"
#include<string.h>

int main()
{
    FILE *fp = fopen("test.c" , "r");
    if(fp == NULL)
    {
        perror("");
        return 1;
    }

    Lexical lexical;
    lexical.filecount = 0;

    while(fscanf(fp , " %[^\n]",lexical.details[lexical.filecount].file) == 1)
    {
        strcat(lexical.details[lexical.filecount].file , "\n");
        lexical.filecount++;
    }

    // fscanf(fp , "%[^\n]\n",lexical.file);
    //printf("size of file -> %lu\n", ftell(fp));

    // for(int i = 0 ; i < lexical.filecount ; i++)
    // {
    //     printf("%s",lexical.details[i].file);
    // }

    fclose(fp);


    lexical_analyzer(&lexical);
    print_the_output(&lexical);

    

}