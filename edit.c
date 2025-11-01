#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"

// Main function to list or edit MP3 tags
void list_mp3_edit(char **argv)
{
    FILE *fp = fopen(argv[4], "rb");    // Open input MP3 file in read-binary mode
    FILE *np = fopen("temp.mp3", "wb"); // Open a temporary file for writing updated data

    if (fp == NULL)
    {
        printf("File Not Found!!\n"); // Error if file does not exist
        invaild_input(argv);
        exit(0);
    }

    edit_title(fp, np, argv); // Start editing or reading title tag
}

// Function to edit or display the Title tag
void edit_title(FILE *fp, FILE *np, char **argv)
{
    char title[4];
    fread(title, sizeof(char), 3, fp);
    title[3] = '\0'; // Null terminate

    if (strcmp(title, "ID3") != 0)
    {
        printf("This is a different file\n");
        exit(0);
    }

    // fwrite(title, sizeof(char), 3, np);
    rewind(fp);
    char header[10];
    fread(header, sizeof(header), 1, fp);
    fwrite(header, sizeof(header), 1, np);

    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp);

    fwrite(tag_title, sizeof(char), 4, np);

    int old_size;
    fread(&old_size, sizeof(int), 1, fp);

    if (strcmp(argv[2], "-t") == 0) // If user wants to Title artist
    {
        swap_endian(&old_size); // Convert
        // printf("old size = %d\n", old_size);
        int new_size = strlen(argv[3]) + 1;
        int temp = new_size;
        // printf("new size = %d\n", new_size);
        swap_endian(&temp); // Convert

        fwrite(&temp, sizeof(int), 1, np);

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np); // Copy  flag bytes

        fwrite(argv[3], sizeof(char), new_size - 1, np); // Write new title name

        fseek(fp, old_size - 1, SEEK_CUR);

        printf("\n\tTITLE UPDATED SUCCESSFULLY\n\n");
    }
    else
    {
        fwrite(&old_size, sizeof(int), 1, np);

        swap_endian(&old_size); // Convert

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np); // Copy  flag bytes

        printf("%-15s: ", "TITLE");
        for (int i = 0; i < old_size - 1; i++)
        {
            char c;
            fread(&c, sizeof(char), 1, fp);
            fwrite(&c, sizeof(char), 1, np);
            printf("%c", c);
        }

        printf("\n");
    }

    edit_Artist(fp, np, argv);
}

void edit_Artist(FILE *fp, FILE *np, char **argv)
{
    char tag_artist[5];
    fread(tag_artist, sizeof(char), 4, fp);
    // tag_artist[4] = '\0'; // Null terminate

    fwrite(tag_artist, sizeof(char), 4, np);
    //                  printf("fp = %ld", ftell(fp));
    //    printf("np = %ld", ftell(np));

    int old_size;
    fread(&old_size, sizeof(int), 1, fp);

    if (strcmp(argv[2], "-a") == 0) // If user wants to edit artist
    {
        swap_endian(&old_size); // Convert
        // printf("old size = %d\n", old_size);
        int new_size = strlen(argv[3]) + 1;
        int temp = new_size;
        swap_endian(&temp); // Convert

        fwrite(&temp, sizeof(int), 1, np); // Write new size

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np); // Copy  flag bytes

        fwrite(argv[3], sizeof(char), new_size - 1, np); // Write new artist name

        fseek(fp, old_size - 1, SEEK_CUR);

        printf("\n\tARTIST UPDATED SUCCESSFULLY\n\n");
    }
    else
    {
        fwrite(&old_size, sizeof(int), 1, np); // Write same size if not editing
        swap_endian(&old_size);                // Convert

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np);
        // printf("fp = %ld", ftell(fp));
        // printf("np = %ld", ftell(np));

        printf("%-15s: ", "ARTIST");
        for (int i = 0; i < old_size - 1; i++)
        {
            char c;
            fread(&c, sizeof(char), 1, fp);
            fwrite(&c, sizeof(char), 1, np);
            printf("%c", c);
        }
        printf("\n");
    }

    edit_Album(fp, np, argv); // Continue to next tag
}

void edit_Album(FILE *fp, FILE *np, char **argv)
{
    char tag_album[5];
    fread(tag_album, sizeof(char), 4, fp);
    // tag_album[4] = '\0'; // Null terminate to safely print

    fwrite(tag_album, sizeof(char), 4, np);

    int old_size;
    fread(&old_size, sizeof(int), 1, fp);

    if (strcmp(argv[2], "-A") == 0) // If user wants to edit album
    {
        swap_endian(&old_size); // Convert
        int new_size = strlen(argv[3]) + 1;
        int temp = new_size;
        swap_endian(&temp);

        fwrite(&temp, sizeof(int), 1, np); // Write new size

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np); // Copy the 3 flag bytes

        fwrite(argv[3], sizeof(char), new_size - 1, np); // Write new album name

        fseek(fp, old_size - 1, SEEK_CUR); // Skip old album data

        printf("\n\tALBUM UPDATED SUCCESSFULLY\n\n");
    }
    else
    {
        fwrite(&old_size, sizeof(int), 1, np); // Copy old size
        swap_endian(&old_size);                // Convert

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np);

        printf("%-15s: ", "ALBUM");
        for (int i = 0; i < old_size - 1; i++)
        {
            char c;
            fread(&c, sizeof(char), 1, fp);
            fwrite(&c, sizeof(char), 1, np);
            printf("%c", c);
        }
        printf("\n");
    }

    edit_Year(fp, np, argv); // Move on to the next tag
}

void edit_Year(FILE *fp, FILE *np, char **argv)
{
    char tag_year[5];
    fread(tag_year, sizeof(char), 4, fp);
    // tag_year[4] = '\0'; // Null terminate for safe printing

    fwrite(tag_year, sizeof(char), 4, np);

    int old_size;
    fread(&old_size, sizeof(int), 1, fp);

    if (strcmp(argv[2], "-y") == 0) // If user wants to edit the year
    {
        swap_endian(&old_size);             // Convert
        int new_size = strlen(argv[3]) + 1; // Include null terminator
        int temp = new_size;
        swap_endian(&temp);

        fwrite(&temp, sizeof(int), 1, np); // Write new size

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np); // Copy flag bytes

        fwrite(argv[3], sizeof(char), new_size - 1, np); // Write new year string

        fseek(fp, old_size - 1, SEEK_CUR); // Skip old year data

        printf("\n\tYEAR UPDATED SUCCESSFULLY\n\n");
    }
    else
    {
        fwrite(&old_size, sizeof(int), 1, np); // Copy old size
        swap_endian(&old_size);                // Convert

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np);

        printf("%-15s: ", "YEAR");
        for (int i = 0; i < old_size - 1; i++)
        {
            char c;
            fread(&c, sizeof(char), 1, fp);
            fwrite(&c, sizeof(char), 1, np);
            printf("%c", c);
        }
        printf("\n");
    }

    edit_Content(fp, np, argv); // Move to the next tag (Content)
}

void edit_Content(FILE *fp, FILE *np, char **argv)
{
    char tag_content[5];
    fread(tag_content, sizeof(char), 4, fp);
    // tag_content[4] = '\0'; // Null terminate

    fwrite(tag_content, sizeof(char), 4, np);

    int old_size;
    fread(&old_size, sizeof(int), 1, fp);

    if (strcmp(argv[2], "-c") == 0) // If user wants to edit content type
    {
        swap_endian(&old_size); // Convert
        int new_size = strlen(argv[3]) + 1;
        int temp = new_size;
        swap_endian(&temp);

        fwrite(&temp, sizeof(int), 1, np); // Write new size

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np); // Copy flag bytes

        fwrite(argv[3], sizeof(char), new_size - 1, np); // Write new content

        fseek(fp, old_size - 1, SEEK_CUR); // Skip old content

        printf("\n\tCONTENT/GENRE UPDATED SUCCESSFULLY\n\n");
    }
    else
    {
        fwrite(&old_size, sizeof(int), 1, np);
        swap_endian(&old_size); // Convert

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np);

        printf("%-15s: ", "CONTENT/GENRE");
        for (int i = 0; i < old_size - 1; i++)
        {
            char c;
            fread(&c, sizeof(char), 1, fp);
            fwrite(&c, sizeof(char), 1, np);
            printf("%c", c);
        }
        printf("\n");
    }

    edit_Composer(fp, np, argv); // Continue to next tag
}

void edit_Composer(FILE *fp, FILE *np, char **argv)
{
    char tag_composer[5];
    fread(tag_composer, sizeof(char), 4, fp);
    // tag_composer[4] = '\0';

    fwrite(tag_composer, sizeof(char), 4, np);

    int old_size;
    fread(&old_size, sizeof(int), 1, fp);

    if (strcmp(argv[2], "-cp") == 0) // If user wants to edit composer
    {
        swap_endian(&old_size); // Convert
        int new_size = strlen(argv[3]) + 1;
        int temp = new_size;
        swap_endian(&temp);

        fwrite(&temp, sizeof(int), 1, np);

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np);

        fwrite(argv[3], sizeof(char), new_size - 1, np); // Write new composer

        fseek(fp, old_size - 1, SEEK_CUR);

        printf("\n\tCOMPOSER UPDATED SUCCESSFULLY\n\n");
    }
    else
    {
        fwrite(&old_size, sizeof(int), 1, np);
        swap_endian(&old_size); // Convert

        char ch[3];
        fread(ch, sizeof(char), 3, fp);
        fwrite(ch, sizeof(char), 3, np);

        printf("%-15s: ", "COMPOSER");
        for (int i = 0; i < old_size - 1; i++)
        {
            char c;
            fread(&c, sizeof(char), 1, fp);
            fwrite(&c, sizeof(char), 1, np);
            printf("%c", c);
        }
        printf("\n");
    }

    printf("\n\tALL TAGS PROCESSED SUCCESSFULLY \n\n");

    // Copy remaining file content after tags

    char buffer[1024];
    int bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), fp)) > 0)
    {
        fwrite(buffer, 1, bytes, np);
    }

    // Close files and replace old MP3 with updated one
    fclose(fp);
    fclose(np);
    remove(argv[4]);
    rename("temp.mp3", argv[4]);
}
