#include <stdio.h>   // Provides printf, puts, and scanf
#include <string.h>  // Provides memcpy

int getParts(const char userIn[]) { // Receives the input string; does not modify it
    char parts[5][100];  // Holds up to 5 number strings, each up to 99 characters
    char operators[4];   // Holds up to 4 operators
    size_t partCount = 0; // Number of parts saved so far
    size_t opCount = 0;   // Number of operators saved so far
    size_t start = 0;     // Index where the current number starts

    for (size_t i = 0; ; i++) { // Scan the input one character at a time
        char c = userIn[i]; // Current character
        int isOperator = c == '+' || c == '-' || c == '*' || c == '/';

        if (!isOperator && c != '\0') // If this isn't an operator or end of string,
            continue;                 // keep scanning

        size_t length = i - start; // Number of characters in the current number

        // Reject an empty number, a number too long for a slot, or too many parts
        if (length == 0 || length >= sizeof parts[0] || partCount >= 5) {
            puts("Invalid expression or too many parts.");
            return 1; // Report an error
        }

        // Copy the current number from userIn into the next parts slot
        memcpy(parts[partCount], userIn + start, length); // 'parts[partsCount]' is the copy destionation, 'userIn' points to the first char of the input array, 'userIn + start' points to the character at index 'start', 'length' is the number of chars/bytes to copy
        parts[partCount][length] = '\0'; // End it so it's a valid C string
        partCount++; // One more number has been saved

        if (c == '\0') // If we've reached the end of the input,
            break;     // stop scanning

        // Make sure there is room to save this operator
        if (opCount >= sizeof operators) {
            puts("Too many operators.");
            return 1; // Report an error
        }

        operators[opCount++] = c; // Save the operator, then increase opCount
        start = i + 1; // The next number starts after this operator
    }

    // // Print the saved numbers
    // for (size_t i = 0; i < partCount; i++)
    //     printf("part: %s\n", parts[i]);

    // // Print the saved operators
    // for (size_t i = 0; i < opCount; i++)
    //     printf("operator: %c\n", operators[i]);

    // Print result->

    // Input an expression:
    // 3+4-5
    // part: 3
    // part: 4
    // part: 5
    // operator: +
    // operator: -

    return 0; // Report success
}

int main(void) {
    printf("Input an expression:\n");

    char userIn[100]; // Buffer to hold the input

    // Read one word, allowing up to 99 characters plus '\0'
    if (scanf("%99s", userIn) != 1) {
        puts("Could not read input.");
        return 1; // Stop if input could not be read
    }

    return getParts(userIn); // Split the input and return its success/error status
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

