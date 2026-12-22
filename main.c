/* 
    Name       : Shreyan Datta
    Batch      : 36A
    Date       : 25-Feb-2026
    Description: Handles command-line arguments, checks operation type
                 (-v for view, -e for edit, -h for help), and calls
                 the appropriate functions in read.c or edit.c
*/

#include <stdio.h>
#include <string.h>
#include "mp3reader.h"

// Tag names and frame IDs
char *tags_arr[6] = {"Title","Artist","Album","Year","Content Type","Comment"};
char *frame_ids[6] = {"TIT2","TPE1","TALB","TYER","TCON","COMM"};

int main(int argc, char *argv[])
{
    // Check if any arguments provided
    if(argc < 2 )
    {
        printf("Not Enough CLA Passed - Please Refer Help Menu\n");
        print_help();
        return 0;
    }

    Tag op = check(argv[1]); // determine operation type

    if(op == e_help)
    {
        print_help(); // show help and exit
        return 0;
    }

    if(op == e_unsupported)
    {
        printf("Unsupported operation\n");
        return 1;
    }

    if(op == e_view) // view mode
    {
        if(argc < 3)
        {
            printf("Not enough CLA Passed\n");
            return 1;
        }
        view_mp3(argv[2]); // call view function
    }

    if(op == e_edit) // edit mode
    {
        if(argc < 5)
        {
            printf("Not enough CLA Passed for edit\n");
            return 1;
        }
        int res = edit_mp3(argv[2], argv[3], argv[4]); // call edit function
        return res;
    }

    return 0;
}