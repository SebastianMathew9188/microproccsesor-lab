#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct symtab {
    char symbol[20];
    int address;
} s[50];

int search(char sym[]) {
    for(int i=0;i<50;i++)
        if(strcmp(s[i].symbol,sym)==0)
            return s[i].address;
    return -1;
}

int main() {
    FILE *inter, *sym;
    char label[20], opcode[20], operand[20];
    int loc;
    int i=0;

    inter = fopen("intermediate.txt","r");
    sym   = fopen("symtab.txt","r");

    if(inter==NULL || sym==NULL) {
        printf("Required files missing!\n");
        return 1;
    }

    /* Read Symbol Table */
    while(fscanf(sym,"%s %d",s[i].symbol,&s[i].address)!=EOF)
        i++;

    printf("\n--- PASS 2 OUTPUT ---\n");
    printf("LOC\tOBJECT CODE\n");

    while(fscanf(inter,"%d %s %s %s",&loc,label,opcode,operand)!=EOF) {

        if(strcmp(opcode,"START")==0 || strcmp(opcode,"END")==0)
            continue;

        if(strcmp(opcode,"WORD")==0)
            printf("%d\t0000%s\n",loc,operand);

        else if(strcmp(opcode,"RESW")==0 || strcmp(opcode,"RESB")==0)
            continue;

        else {
            int addr = search(operand);
            if(addr!=-1)
                printf("%d\t%s %d\n",loc,opcode,addr);
            else
                printf("%d\t%s 0000\n",loc,opcode);
        }
    }

    fclose(inter);
    fclose(sym);
    return 0;
}