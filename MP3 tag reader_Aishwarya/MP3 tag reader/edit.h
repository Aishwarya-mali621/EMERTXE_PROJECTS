#ifndef EDIT_H
#define EDIT_H
#include "common.h"

/* Parses and validates command-line arguments for editing */
Status_e val_edit_args(char *argv[], Fileinfo *fileInfo);

/* Opens the original MP3 and temporary file for editing */
Status_e open_file_edit(Fileinfo *fileInfo);

/* Reads 4-character frame tags from MP3 and copies them to temp file */
Status_e read_tags(char *c, Fileinfo *fileInfo);

/* Reads the size of a frame, converts to host endian, stores in fileInfo->size */
Status_e read_frame_size(Fileinfo *fileInfo);

/* Main editing function: modifies specified tags in the MP3 */
Status_e edit_file(Fileinfo *fileInfo);

#endif