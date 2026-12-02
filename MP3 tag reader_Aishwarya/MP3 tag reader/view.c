#include <stdlib.h>
#include "common.h"
#include "view.h"


Status_v open_file(Fileinfo *fileInfo)
{
    
    fileInfo->mp3_file = fopen(fileInfo->mp3_fname, "rb");// Open MP3 file in read mode


    if (fileInfo->mp3_file == NULL)// Check whether file opened successfully
    {
        return v_Failure;
    }

    return v_Success;
}

Status validate_file(char *argv, Fileinfo *fileInfo)// Check whether the given file is an MP3 file
{
    int i = 0;

    while (argv[i] != '.')// Find the '.' in the file name
        i++;

    if (strcmp(argv + i, ".mp3") == 0) // Check whether extension is .mp3
    {
        fileInfo->mp3_fname = argv;    // Store the MP3 file name
        return op_Success;
    }

    return op_Failure;
    
}

Status_v read_tag(char c[5],Fileinfo *fileInfo)
{
    long int x = ftell(fileInfo->mp3_file);

    fread(c,4,1,fileInfo->mp3_file);

    c[4]=0;

    if(ftell(fileInfo->mp3_file) == x)
        return v_Failure;

    return v_Success;
}

Status_v read_size(Fileinfo *fileInfo)
{
	long int x = ftell(fileInfo->mp3_file);

	int *p = malloc(1*sizeof(int));
 
	fread(p,4,1,fileInfo -> mp3_file);
	fileInfo -> size = *p;

	unsigned int ptr = fileInfo -> size;
	unsigned char *cptr = (unsigned char *)&ptr;

	for(int i=0;i<2;i++)
	{
		char t = cptr[i];
		cptr[i] = cptr[4 - i - 1];
		cptr[4 - 1 - i] = t;
	}
     
	fileInfo -> size = ptr;
	free(p);
	if(ftell(fileInfo -> mp3_file) == x)
		return v_Failure;
	return v_Success;
}

char *read_tag_content(Fileinfo *fileInfo)
{
   
        fseek(fileInfo->mp3_file,3,SEEK_CUR);
    
        int x=fileInfo->size - 1;
    
        char *ch=malloc(x + 1);
    
        fread(ch, x, 1, fileInfo -> mp3_file);
    
        ch[x] = 0;
    
        return ch;
 
}



Status_v view_file(Fileinfo *fileInfo)// Read and display MP3 metadata
{
    // Open the MP3 file
    int res = open_file(fileInfo);

    if (res == v_Failure)// Check whether file opened
    {
        printf("ERROR: File not opened\n");
        return v_Failure;
    }

    printf("File opened successfully\n");

    // Skip the 10-byte ID3 header
    // Pointer moves to the first frame
    fseek(fileInfo->mp3_file, 10, SEEK_SET);

    // Store 6 frame IDs
    char (*cptr)[5] = malloc(6 * sizeof(char *));


    printf("---------------------------------------------------------\n");
    printf("\t🎵         MP3 TAG READER AND EDITOR FOR ID3V2     🎶\n");
    printf("---------------------------------------------------------\n");
    printf("                   ID3 TAG METADATA                   \n");
    printf("----------------------------------------------------------\n");

    int i = 0;

    // Read 6 metadata frames
    while(i < 6)
	{
		res=read_tag(cptr[i],fileInfo);
		if(res == v_Failure)
			return v_Failure;
		res=read_size(fileInfo);
		if(res == v_Failure)
			return v_Failure;
		char *content = read_tag_content(fileInfo);

if (strcmp(cptr[i], "TIT2") == 0)
    printf("TITLE   : %s\n", content);

else if (strcmp(cptr[i], "TPE1") == 0)
    printf("ARTIST  : %s\n", content);

else if (strcmp(cptr[i], "TALB") == 0)
    printf("ALBUM   : %s\n", content);

else if (strcmp(cptr[i], "TRCK") == 0)
    printf("TRACK   : %s\n", content);

else if (strcmp(cptr[i], "TCON") == 0)
    printf("MUSIC   : %s\n", content);

else if (strcmp(cptr[i], "TXXX") == 0)
    printf("COMMENT : %s\n", content);
            i++;
	}
    printf("----------------------------------------------------------\n");

    return v_Success;
}