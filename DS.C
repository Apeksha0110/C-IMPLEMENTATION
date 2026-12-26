#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    float *readings = NULL;
    size_t size = 0;
    size_t capacity = 4;
    float value;
    float *temp;
    size_t i;

    /* Allocate initial storage */
    readings = (float *)malloc(capacity * sizeof(float));
    if (readings == NULL)
    {
        printf("Initial memory allocation failed.\n");
        return 1;
    }

    printf("Enter soil moisture readings (0 to 100).\n");
    printf("Enter -1 to finish:\n");

    while (1)
    {
        if (scanf("%f", &value) != 1)
        {
            printf("Invalid input.\n");
            break;
        }

        if (value == -1)
            break;

        if (value < 0 || value > 100)
        {
            printf("Reading must be between 0 and 100.\n");
            continue;
        }

        /* Expand array when it becomes full */
        if (size == capacity)
        {
            size_t newCapacity = capacity * 2;

            temp = (float *)realloc(
                readings, newCapacity * sizeof(float));

            if (temp == NULL)
            {
                printf("Memory expansion failed.\n");
                break; /* Original readings pointer is still valid */
            }

            readings = temp;
            capacity = newCapacity;
            printf("Capacity increased to %zu readings.\n",
                   capacity);
        }

        readings[size] = value;
        size++;
    }

    printf("\nStored readings: ");
    if (size == 0)
    {
        printf("No readings available.\n");
    }
    else
    {
        for (i = 0; i < size; i++)
            printf("%.1f%% ", readings[i]);

        printf("\nLatest moisture reading: %.1f%%\n",
               readings[size - 1]);

        if (size == 1)
        {
            printf("Trend: Not enough readings.\n");
        }
        else if (readings[size - 1] >
                 readings[size - 2])
        {
            printf("Trend: Increasing.\n");
        }
        else if (readings[size - 1] <
                 readings[size - 2])
        {
            printf("Trend: Decreasing.\n");
        }
        else
        {
            printf("Trend: Stable.\n");
        }
    }

    printf("Number of readings: %zu\n", size);
    printf("Allocated capacity: %zu\n", capacity);

    /* Release dynamically allocated memory */
    free(readings);
    readings = NULL;

    return 0;
}