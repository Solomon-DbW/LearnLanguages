#include <stdio.h>
#include <math.h>
#include <string.h>

int getParts(const char userIn[]) {
    char parts[5][100];
    char operators[4];
    size_t partCount = 0, opCount = 0, start = 0; // size_t is an unsigned integer type used for sizes and counts

    for (size_t i = 0; ; i++) {
        char c = userIn[i];
        int isOperator = c == '+' || c == '-' || c == '*' || c == '/'; // Checks if the current character is an operator

        if (!isOperator && c != '\0') // Skips characters that aren't operators or the end of the string
            continue;

        size_t length = i - start;

        if (length == 0 || length >= sizeof parts[0] || partCount >= 5) {
            puts("Invalid expression or too many parts.");
            return 1;
        }

        memcpy(parts[partCount], userIn + start, length); // Copies the specified number of bytes into the current part
        parts[partCount][length] = '\0'; // Adds the string terminator
        partCount++;

        if (c == '\0')
            break;

        if (opCount >= sizeof operators) {
            puts("Too many operators.");
            return 1;
        }

        operators[opCount++] = c;
        start = i + 1; // Marks where the next number starts
    }

    // For input "12+34*5", parts are "12", "34", "5"
    // The operators are '+', '*'
    for (size_t i = 0; i < partCount; i++)
        printf("part: %s\n", parts[i]);

    for (size_t i = 0; i < opCount; i++)
        printf("operator: %c\n", operators[i]);

    return 0; // Indicates success
}

int main(void) {
    printf("Input an expression:\n");

    char userIn[100];

    if (scanf("%99s", userIn) != 1) {
        puts("Could not read input.");
        return 1;
    }

    return getParts(userIn);
}

int add(int numA, int numB) {
    return numA + numB;
}

int sub(int numA, int numB) {
    return numA - numB;
}

int times(int numA, int numB) {
    return numA * numB;
}

int div(int numA, int numB) {
    return numA / numB;
}

