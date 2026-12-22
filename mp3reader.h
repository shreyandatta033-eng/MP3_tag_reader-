#ifndef MP3READER_H
#define MP3READER_H

// enums for success/failure
typedef enum
{
    e_success,
    e_failure
} Operation;

//enums for command line operation types
typedef enum
{
    e_view,
    e_edit,
    e_help,
    e_unsupported
} Tag;

// check the operation (-v, -e, -h)
Tag check(char *symbol);

// print help menu
void print_help();

// view MP3 tags
void view_mp3(const char *filename);

// edit MP3 tags
int edit_mp3(const char *tag_symbol, const char *new_data, const char *filename);

// tag names for display
extern char *tags_arr[6];

// corresponding ID3v2.3 frame IDs
extern char *frame_ids[6];

#endif