#ifndef VIEW_H
#define VIEW_H

Status_v view_file(Fileinfo *fileInfo);

Status_v open_file(Fileinfo *fileInfo);

Status_v read_tag(char *ch, Fileinfo *fileInfo);

Status_v read_size(Fileinfo *FileInfo);

char *read_tag_content(Fileinfo *fileInfo);

#endif
