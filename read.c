/* 
    Name : Shreyan Datta
    Batch: 36A
    Date : 25-Feb-2026
    Description: Contains the function to read and display ID3v2.3 tags
                 from an MP3 file in a user-friendly format. Only supports
                 viewing predefined tags: Title, Artist, Album, Year,
                 Content Type, Comment.
*/


#include <stdio.h>
#include <stdlib.h>
#include "mp3reader.h"

void view_mp3(const char *filename)
{
    FILE *mp3_ptr = fopen(filename, "rb"); // open file for reading
    if(mp3_ptr == NULL)
    {
        printf("File open failed\n");
        return;
    }

    fseek(mp3_ptr,10,SEEK_SET); // skip ID3 header

    for(int i=0;i<6;i++)
    {
        char tag[5];
        unsigned int size;
        fread(tag,1,4,mp3_ptr); // read frame ID
        tag[4]='\0';
        fread(&size,1,4,mp3_ptr); // read frame size

        int result = 0;
        for(int j=0;j<4;j++) // Convert big endian size to int
        {
            result = (result << 8) | (size & 0xFF);
            size >>= 8;
        }

        fseek(mp3_ptr,2,SEEK_CUR); // Skip flags

        char *arr = malloc(result+1); // Allocate buffer
        fread(arr,1,result,mp3_ptr); // Read frame content
        arr[result]='\0';

        printf("%-13s : %-50s\n", tags_arr[i], arr+1); // Print frame

        free(arr); // Free memory
    }

    fclose(mp3_ptr); // Close file
}