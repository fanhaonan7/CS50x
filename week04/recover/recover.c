#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFERSIZE 512

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open %s.\n", argv[1]);
        return 1;
    }

    // Create a buffer for a block of data
    uint8_t buffer[BUFFERSIZE];

    // While there's still data left to read from the memory card
    int i = 0;
    FILE *img = NULL;
    char filename[8];
    while (fread(buffer, 1, BUFFERSIZE, card) == BUFFERSIZE)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            if (i > 0)
                fclose(img);

            sprintf(filename, "%03i.jpg", i);
            img = fopen(filename, "w");
            if (img == NULL)
            {
                printf("Could not open %s.\n", filename);
                return 1;
            }
            fwrite(buffer, 1, BUFFERSIZE, img);
            i++;
        }
        else
        {
            if (i > 0)
                fwrite(buffer, 1, BUFFERSIZE, img);
        }
    }
    if (i > 0)
        fclose(img);
    fclose(card);
}
