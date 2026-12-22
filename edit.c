/* 
    Name : Shreyan Datta
    Batch : 36A
    Date  : 25-Feb-2026
    Description: Contains the function to safely edit a specific ID3v2.3
                 tag in an MP3 file. Uses a temporary file to copy all
                 data, modifies only the selected tag, and replaces the
                 original MP3 file to prevent corruption.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3reader.h"

int edit_mp3(const char *tag_symbol, const char *new_data, const char *filename)
{
    FILE *mp3_ptr = fopen(filename, "rb"); // Open original file
    if(mp3_ptr == NULL)
    {
        printf("File open failed\n");
        return 1;
    }

    FILE *tmp_ptr = fopen("temp.mp3", "wb"); // temp file to write edited data
    if(tmp_ptr == NULL)
    {
        printf("Cannot create temporary file\n");
        fclose(mp3_ptr);
        return 1;
    }

    unsigned char header[10];
    fread(header,1,10,mp3_ptr); // Copy ID3 header
    fwrite(header,1,10,tmp_ptr);

    // Determine which tag to edit
    int tag_index = -1;
    if(strcmp(tag_symbol,"-t")==0) tag_index=0;
    else if(strcmp(tag_symbol,"-A")==0) tag_index=1;
    else if(strcmp(tag_symbol,"-a")==0) tag_index=2;
    else if(strcmp(tag_symbol,"-y")==0) tag_index=3;
    else if(strcmp(tag_symbol,"-c")==0) tag_index=4;
    else if(strcmp(tag_symbol,"-C")==0) tag_index=5;

    if(tag_index==-1) // Invalid tag
    {
        printf("Invalid tag to edit\n");
        fclose(mp3_ptr);
        fclose(tmp_ptr);
        remove("temp.mp3");
        return 1;
    }

    char newtext[256];
    strncpy(newtext, new_data, sizeof(newtext)-1); // Copy new text
    newtext[sizeof(newtext)-1]='\0';

    // loop through 6 main frames
    for(int i=0;i<6;i++)
    {
        char frame[4];
        unsigned int size;
        fread(frame,1,4,mp3_ptr); // read frame ID
        frame[4]='\0';
        fread(&size,1,4,mp3_ptr); // read size

        int frame_size=0;
        for(int j=0;j<4;j++) frame_size = (frame_size<<8) | (size & 0xFF); // big to little endian

        unsigned char flags[2];
        fread(flags,1,2,mp3_ptr); // read flags

        char *data = malloc(frame_size);
        fread(data,1,frame_size,mp3_ptr); // read frame content

        if(i==tag_index) // edit this frame
        {
            int new_len = strlen(newtext)+1; // +1 encoding byte
            unsigned char size_bytes[4]; // new size bytes
            size_bytes[0]=(new_len>>24)&0xFF;
            size_bytes[1]=(new_len>>16)&0xFF;
            size_bytes[2]=(new_len>>8)&0xFF;
            size_bytes[3]=new_len & 0xFF;

            fwrite(frame,1,4,tmp_ptr);    // frame ID
            fwrite(size_bytes,1,4,tmp_ptr);// frame size
            fwrite(flags,1,2,tmp_ptr);    // flags
            fputc(data[0], tmp_ptr);      // encoding byte
            fwrite(newtext,1,strlen(newtext), tmp_ptr); // New text
        }
        else
        {
            unsigned char size_bytes[4]; // old frame size
            size_bytes[0]=(frame_size>>24)&0xFF;
            size_bytes[1]=(frame_size>>16)&0xFF;
            size_bytes[2]=(frame_size>>8)&0xFF;
            size_bytes[3]=frame_size &0xFF;

            fwrite(frame,1,4,tmp_ptr);
            fwrite(size_bytes,1,4,tmp_ptr);
            fwrite(flags,1,2,tmp_ptr);
            fwrite(data,1,frame_size,tmp_ptr);
        }

        free(data); // Free memory
    }

    // Copy remaining audio to temp file
    unsigned char buffer[1024];
    size_t n;
    while((n=fread(buffer,1,sizeof(buffer),mp3_ptr))>0)
        fwrite(buffer,1,n,tmp_ptr);

    fclose(mp3_ptr);
    fclose(tmp_ptr);

    remove(filename);           // delete original
    rename("temp.mp3", filename);// Replace with temp

    printf("Tag updated successfully!\n");
    return 0;
}