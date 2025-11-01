

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//----------------------------------------------------
// Common Utility Functions
//----------------------------------------------------
void swap_endian(int *size);
void list_help(char *argv[]);
void invaild_input(char *argv[]);

//----------------------------------------------------
// View Functions
//----------------------------------------------------
void list_mp3_view(char **argv);
void view_title(FILE *fp);
void view_Artist(FILE *fp);
void view_Album(FILE *fp);
void view_year(FILE *fp);
void view_content(FILE *fp);
void view_composer(FILE *fp);

//----------------------------------------------------
// Edit Functions
//----------------------------------------------------
void list_mp3_edit(char **argv);
void edit_title(FILE *fp, FILE *np, char **argv);
void edit_Artist(FILE *fp, FILE *np, char **argv);
void edit_Album(FILE *fp, FILE *np, char **argv);
void edit_Year(FILE *fp, FILE *np, char **argv);
void edit_Content(FILE *fp, FILE *np, char **argv);
void edit_Composer(FILE *fp, FILE *np, char **argv);


