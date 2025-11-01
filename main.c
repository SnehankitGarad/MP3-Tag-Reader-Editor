/*
Project Name - Mp3_Tag_Reader
Name - Snehankit Santosh Garad
Date - 29/10/2025
Batch Id - 25021E-22
Language - C language

Description - In this project we have read Mp3 tags.
This project is written in C language.

This project has two parts :- 1. View and 2. Edit

It is used to read and display the hidden information (tags) stored inside an MP3 song file.

Every MP3 file contains some extra details called ID3 tags, such as:

1.Title – name of the song

2.Artist – who sang the song

3.Album – name of the album

4.Year – when the song was released

5.Content Type – type of music

6.Composer – who composed the song

The program opens the MP3 file and reads these details from the ID3 tag section.

It uses file handling functions like fopen, fread, and fseek to read the data in binary format.

The program also converts data from Big Endian to Little Endian format to correctly read the stored values.

This project helps to understand:

How information is stored inside MP3 files

How to handle and read binary files in C

How to extract and display structured data from a file
*/

#include "header.h"
// #include"header.c"

int main(int argc, char *argv[])
{

  char v, e, h;
  if (argc < 2) // No arguments provided
  {
    invaild_input(argv);
  }
  else if (strcmp(argv[1], "-v") == 0 && argc == 3)
  {
    list_mp3_view(argv);
  }

  else if (strcmp(argv[1], "-e") == 0 && argc == 5)
  {
    if ((strcmp(argv[2], "-a") == 0) || (strcmp(argv[2], "-t") == 0) || (strcmp(argv[2], "-A") == 0) || (strcmp(argv[2], "-y") == 0) || (strcmp(argv[2], "-c") == 0) || (strcmp(argv[2], "-C") == 0))
    {
      list_mp3_edit(argv);
    }
  }
  
  
  else if (strcmp(argv[1], "-v") == 0) // View mode
  {
    if (argc != 3) // ./a.out -v <filename.mp3>
    {
      invaild_input(argv);
    }
  }
  else if (strcmp(argv[1], "-e") == 0) // Edit mode
  {
    if (argc != 5) // ./a.out -e <-t/-a/-y/-A/-c/-C> <new_value> <filename.mp3>
    {
      invaild_input(argv);
    }
  }
  else
  {
    invaild_input(argv);
  }

  if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
  {
    list_help(argv);
  }
}
