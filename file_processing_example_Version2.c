/*
NAME:LYDIA RESIATO
REG:CT100/G/26275/25
DESCRIPTION:CAT2_Q3    
*/



#include <stdio.h>
#include <stdlib.h>

#define COUNT 10

// Function to write user input to "input.txt"
void write_input() {
    FILE *fout = fopen("input.txt", "w");
    if (fout == NULL) {
        printf("Error opening input.txt for writing!\n");
        exit(1);
    }

    int num;
    printf("Enter %d integers:\n", COUNT);
    for (int i = 0; i < COUNT; i++) {
        printf("Integer %d: ", i + 1);
        scanf("%d", &num);
        fprintf(fout, "%d\n", num);
    }
    fclose(fout);
    printf("Numbers saved to input.txt\n");
}

// Function to read from "input.txt", compute sum and average, and write to "output.txt"
void process_and_write_output() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "w");
    if (fin == NULL) {
        printf("Error opening input.txt for reading!\n");
        exit(1);
    }
    if (fout == NULL) {
        printf("Error opening output.txt for writing!\n");
        fclose(fin);
        exit(1);
    }

    int num, sum = 0, count = 0;
    while (fscanf(fin, "%d", &num) == 1) {
        sum += num;
        count++;
    }

    if (count != COUNT) {
        printf("Error: input.txt does not contain exactly %d integers!\n", COUNT);
        fclose(fin); fclose(fout);
        exit(1);
    }

    double average = (double)sum / count;
    fprintf(fout, "Sum: %d\nAverage: %.2f\n", sum, average);

    fclose(fin);
    fclose(fout);
    printf("Sum and average saved to output.txt\n");
}

// Function to display contents of both files
void display_files() {
    char filename[20];
    char buffer[100];
    FILE *fp;

    for (int i = 0; i < 2; i++) {
        if (i == 0) strcpy(filename, "input.txt");
        else strcpy(filename, "output.txt");

        fp = fopen(filename, "r");
        if (fp == NULL) {
            printf("Error opening %s for reading!\n", filename);
            continue;
        }
        printf("\nContents of %s:\n", filename);
        printf("------------------------------\n");
        while (fgets(buffer, sizeof(buffer), fp)) {
            printf("%s", buffer);
        }
        printf("------------------------------\n");
        fclose(fp);
    }
}

int main() {
    write_input();
    process_and_write_output();
    display_files();

    return 0;
}