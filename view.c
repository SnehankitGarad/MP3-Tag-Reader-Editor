#include "header.h" // Include header file containing function declarations and required headers

char content[1024]; // Buffer to hold MP3 data temporarily

// Function to convert an integer from Big Endian to Little Endian format

void swap_endian(int *num)
{
    char *p = (char *)num;
    for (int i = 0; i < 2; i++)
    {
        char temp = p[i];
        p[i] = p[3 - i];
        p[3 - i] = temp;
    }
}


// Function to start viewing tags of the MP3 file
void list_mp3_view(char **argv)
{
    FILE *fp = fopen(argv[2], "rb"); // Open MP3 file in read-binary mode
    if (fp == NULL)
    {
        printf("File not found!!\n");
        invaild_input(argv); // If file not found, exit program
        exit(0);
    }

    view_title(fp); // Start viewing from Title tag
}

// Function to read and display the Title tag
void view_title(FILE *fp)
{
    char title[4];
    fread(title, sizeof(char), 3, fp); // Read "ID3" header identifier (first 3 bytes)

    if (strcmp(title, "ID3") != 0) // Validate MP3 header
    {
        printf("This is a different file\n");
        exit(0);
    }
    printf("=========================================\n");
    printf("\t MP3 TAGS DETAILS\n");
    printf("=========================================\n\n");

    fseek(fp, 7, SEEK_CUR); // Skip version, revision, and flags bytes

    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp); // Read the frame ID (TIT2 for title)

    int size;
    fread(&size, sizeof(int), 1, fp); // Read the size of the title frame
    swap_endian(&size);          // Convert size to little endian

    fseek(fp, 3, SEEK_CUR); // Skip 3 bytes of frame flags and encoding
    printf("%-15s: ", "Title");

    // printf("Title: ");
    for (int i = 0; i < size - 1; i++) // Print title text
    {
        char ch;
        fread(&ch, sizeof(char), 1, fp);
        printf("%c", ch);
    }
    printf("\n");

    view_Artist(fp); // Move on to next tag: Artist
}

// Function to read and display the Artist tag
void view_Artist(FILE *fp)
{
    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp); // Read artist tag (TPE1)

    int size;
    fread(&size, sizeof(int), 1, fp);
    swap_endian(&size);
    fseek(fp, 3, SEEK_CUR); // Skip flag bytes

    printf("%-15s: ", "Artist");

    for (int i = 0; i < size - 1; i++) // Print artist name
    {
        char ch;
        fread(&ch, sizeof(char), 1, fp);
        printf("%c", ch);
    }
    printf("\n");
    view_Album(fp); // Continue to Album tag
}

// Function to read and display the Album tag
void view_Album(FILE *fp)
{
    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp); // Read album tag (TALB)

    int size;
    fread(&size, sizeof(int), 1, fp);
    swap_endian(&size);

    fseek(fp, 3, SEEK_CUR);

    printf("%-15s: ", "Album");

    for (int i = 0; i < size - 1; i++) // Print album name
    {
        char ch;
        fread(&ch, sizeof(char), 1, fp);
        printf("%c", ch);
    }
    printf("\n");
    view_year(fp); // Continue to Year tag
}

// Function to read and display the Year tag
void view_year(FILE *fp)
{
    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp); // Read year tag (TYER)

    int size;
    fread(&size, sizeof(int), 1, fp);
    swap_endian(&size);

    fseek(fp, 3, SEEK_CUR);

    printf("%-15s: ", "Year");
    for (int i = 0; i < size - 1; i++) // Print year
    {
        char ch;
        fread(&ch, sizeof(char), 1, fp);
        printf("%c", ch);
    }
    printf("\n");
    view_content(fp); // Continue to Content Type tag
}

// Function to read and display the Content Type tag
void view_content(FILE *fp)
{
    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp); // Read content type tag (TCON)

    int size;
    fread(&size, sizeof(int), 1, fp);
    swap_endian(&size);

    fseek(fp, 3, SEEK_CUR);

    printf("%-15s: ", "Content");
    for (int i = 0; i < size - 1; i++) // Print content type (e.g., Pop, Rock)
    {
        char ch;
        fread(&ch, sizeof(char), 1, fp);
        printf("%c", ch);
    }
    printf("\n");

    view_composer(fp); // Continue to Composer tag
}

// Function to read and display the Composer tag
void view_composer(FILE *fp)
{
    char tag_title[5];
    fread(tag_title, sizeof(char), 4, fp); // Read composer tag (TCOM)

    int size;
    fread(&size, sizeof(int), 1, fp);
    swap_endian(&size);
    // printf("%d\n",size);

    fseek(fp, 3, SEEK_CUR);

    printf("%-15s: ", "Composer");
    for (int i = 0; i < size - 1; i++) // Print composer name
    {
        char ch;
        fread(&ch, sizeof(char), 1, fp);
        printf("%c", ch);
    }
    printf("\n");
    printf("=========================================\n");
    printf("\t Tags Read Successfully \n");
    printf("=========================================\n\n");
}

// Function to print help/usage information for editing commands
void list_help(char *argv[])
{
    printf("-t\t-\tModify a Title\n");
    printf("-a\t-\tModify an Artist\n");
    printf("-A\t-\tModify an Album\n");
    printf("-y\t-\tModify a Year\n");
    printf("-c\t-\tModify a Composer\n");
    printf("-C\t-\tModify a Content type\n");
}

void invaild_input(char **argv)
{
    printf("\nInvalid input!\n");
    printf("Usage:\n");
    printf("  %s -v <filename.mp3>\n", argv[0]);
    printf("  %s -e <-t/-a/-y/-A> <new_value> <filename.mp3>\n", argv[0]);
    exit(0);
}
