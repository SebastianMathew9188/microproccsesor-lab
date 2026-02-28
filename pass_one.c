#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    FILE *fp;
    char label[20], opcode[20], operand[20];
    int locctr = 0, start = 0;
    int length;

    fp = fopen("input.txt", "r");

    if(fp == NULL) {
        printf("Cannot open file\n");
        return 1;
    }

    printf("\n--- PASS 1 OUTPUT ---\n");
    printf("LC\tLABEL\tOPCODE\tOPERAND\n");

    fscanf(fp, "%s %s %s", label, opcode, operand);

    if(strcmp(opcode, "START") == 0) {
        start = atoi(operand);
        locctr = start;
        printf("%d\t%s\t%s\t%s\n", locctr, label, opcode, operand);
        fscanf(fp, "%s %s %s", label, opcode, operand);
    }

    while(strcmp(opcode, "END") != 0) {

        printf("%d\t%s\t%s\t%s\n", locctr, label, opcode, operand);

        if(strcmp(label, "**") != 0) {
            printf("Symbol Added: %s -> %d\n", label, locctr);
        }

        if(strcmp(opcode, "WORD") == 0)
            locctr += 3;

        else if(strcmp(opcode, "RESW") == 0)
            locctr += 3 * atoi(operand);

        else if(strcmp(opcode, "RESB") == 0)
            locctr += atoi(operand);

        else
            locctr += 3;   // default instruction length

        fscanf(fp, "%s %s %s", label, opcode, operand);
    }

    printf("%d\t%s\t%s\t%s\n", locctr, label, opcode, operand);

    length = locctr - start;

    printf("\nProgram Length = %d\n", length);

    fclose(fp);
    return 0;
}