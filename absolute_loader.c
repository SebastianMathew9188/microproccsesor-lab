#include <stdio.h>
#include <string.h>

int main() {
    char record[10];
    int address;
    char objectCode[20];

    printf("\n--- Absolute Loader Simulation ---\n");

    while (1) {
        printf("\nEnter Record Type (H/T/E): ");
        scanf("%s", record);

        if (strcmp(record, "H") == 0) {
            printf("Header Record Read\n");
        }

        else if (strcmp(record, "T") == 0) {
            printf("Enter Starting Address: ");
            scanf("%d", &address);

            printf("Enter Object Code: ");
            scanf("%s", objectCode);

            printf("Loading Object Code...\n");
            printf("Address\tContent\n");
            printf("%d\t%s\n", address, objectCode);
        }

        else if (strcmp(record, "E") == 0) {
            printf("End Record Found. Loading Completed.\n");
            break;
        }

        else {
            printf("Invalid Record Type!\n");
        }
    }

    return 0;
}