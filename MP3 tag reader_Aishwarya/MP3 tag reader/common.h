#ifndef COMMON
#define COMMON
#include <stdio.h>
#include <string.h>


typedef struct 
{
    FILE *mp3_file;
    char *mp3_fname;
    int size;
    FILE *temp_mp3;
    char *tag_change;
    char *tag;
    unsigned int tag_size;
}Fileinfo;

typedef enum
{
    v_Failure,
    v_Success
}Status_v;

typedef enum
{
    e_Failure,
    e_Success
}Status_e;

typedef enum
{
    op_Failure,
    op_Success
}Status;

typedef enum
{
    op_view,
    op_edit,
    op_help
}Status_op;



Status_op check_operation(char *);

Status_e edit_file(Fileinfo *fileinfo);

Status validate_file(char *argv, Fileinfo *fileInfo);

#endif


