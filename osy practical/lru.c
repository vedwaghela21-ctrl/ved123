#include <stdio.h>

int main()
{
    int frames, pages;

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    printf("Enter number of pages: ");
    scanf("%d", &pages);

    int ref[pages];

    printf("Enter reference string:\n");
    for (int i = 0; i < pages; i++)
    {
        scanf("%d", &ref[i]);
    }

    int frame[frames], time[frames];
    int count = 0, faults = 0;

    // Initialize frames
    for (int i = 0; i < frames; i++)
    {
        frame[i] = -1;
        time[i] = 0;
    }

    for (int i = 0; i < pages; i++)
    {
        int found = 0;

        // Check if page already exists
        for (int j = 0; j < frames; j++)
        {
            if (frame[j] == ref[i])
            {
                count++;
                time[j] = count;
                found = 1;
                break;
            }
        }

        // If page fault occurs
        if (!found)
        {
            int min = 0;

            // Find Least Recently Used page
            for (int j = 1; j < frames; j++)
            {
                if (time[j] < time[min])
                {
                    min = j;
                }
            }

            frame[min] = ref[i];
            count++;
            time[min] = count;
            faults++;
        }

        // Display frames
        printf("\nFrames: ");
        for (int j = 0; j < frames; j++)
        {
            if (frame[j] != -1)
                printf("%d ", frame[j]);
            else
                printf("- ");
        }
    }

    printf("\n\nTotal Page Faults = %d\n", faults);

    return 0;
}
