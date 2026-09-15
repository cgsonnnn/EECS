/**
 * Project 1
 * Assembler code fragment for LC-2K
 */

#include <stdbool.h>
#include <errno.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Every LC2K file will contain less than 1000 lines of assembly.
#define MAXLINELENGTH 1000

int readAndParse(FILE *, char *, char *, char *, char *, char *);
static void checkForBlankLinesInCode(FILE *inFilePtr);
static inline int isNumber(char *);
static inline void printHexToFile(FILE *, int);
static int endsWith(char *, char *);
int between_0_8(int num);

int main(int argc, char **argv)
{
    char *inFileString, *outFileString;
    FILE *inFilePtr, *outFilePtr;
    char label[MAXLINELENGTH], opcode[MAXLINELENGTH], arg0[MAXLINELENGTH],
        arg1[MAXLINELENGTH], arg2[MAXLINELENGTH];

    if (argc != 3)
    {
        printf("error: usage: %s <assembly-code-file> <machine-code-file>\n",
               argv[0]);
        exit(1);
    }

    inFileString = argv[1];
    outFileString = argv[2];

    if (!endsWith(inFileString, ".as") &&
        !endsWith(inFileString, ".s") &&
        !endsWith(inFileString, ".lc2k"))
    {
        printf("warning: assembly code file does not end with .as, .s, or .lc2k\n");
    }

    if (!endsWith(outFileString, ".mc"))
    {
        printf("error: machine code file must end with .mc\n");
        exit(1);
    }

    inFilePtr = fopen(inFileString, "r");
    if (inFilePtr == NULL)
    {
        printf("error in opening %s\n", inFileString);
        exit(1);
    }

    // Check for blank lines in the middle of the code.
    checkForBlankLinesInCode(inFilePtr);

    outFilePtr = fopen(outFileString, "w");
    if (outFilePtr == NULL)
    {
        printf("error in opening %s\n", outFileString);
        exit(1);
    }
    char labeltable[1000][MAXLINELENGTH];
    int labelcount = 0;
    while (readAndParse(inFilePtr, label, opcode, arg0, arg1, arg2))
    {
        if (label[0] != '\0')
        {
            strcpy(labeltable[labelcount++], label);
        }
        else
        {
            snprintf(labeltable[labelcount], sizeof(labeltable[labelcount]), "%d", labelcount);
            labelcount++;
        }
    }
    for (int i = 0; i < labelcount; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (strcmp(labeltable[i], labeltable[j]) == 0)
            {
                exit(1);
            }
        }
    }
    rewind(inFilePtr);
    int current_address = 0;
    while (readAndParse(inFilePtr, label, opcode, arg0, arg1, arg2))
    {
        int binary = 0b0;
        if (!strcmp(opcode, "add"))
        {
            if (!isNumber(arg0) || !isNumber(arg1) || !isNumber(arg2))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);
            int oprand1 = atoi(arg1);
            int oprand2 = atoi(arg2);
            if (!between_0_8(oprand0) || !between_0_8(oprand1) || !between_0_8(oprand2))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
            binary += (oprand1 << 16);
            binary += oprand2;
        }
        else if (!strcmp(opcode, "nor"))
        {
            binary += (1 << 22);
            if (!isNumber(arg0) || !isNumber(arg1) || !isNumber(arg2))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);
            int oprand1 = atoi(arg1);
            int oprand2 = atoi(arg2);
            if (!between_0_8(oprand0) || !between_0_8(oprand1) || !between_0_8(oprand2))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
            binary += (oprand1 << 16);
            binary += oprand2;
        }

        else if (!strcmp(opcode, "lw"))
        {
            binary += (2 << 22);
            if (!isNumber(arg0) || !isNumber(arg1))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);
            int oprand1 = atoi(arg1);
            if (!between_0_8(oprand0) || !between_0_8(oprand1))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
            binary += (oprand1 << 16);
            if (isNumber(arg2))
            {
                int oprand2 = atoi(arg2);
                if (oprand2 >= 32768 || oprand2 < -32768)
                {
                    exit(1);
                }
                unsigned int field = (unsigned int)oprand2 & 0xFFFF;
                binary += field;
            }
            else
            {
                int flag = 1;
                for (int i = 0; i < labelcount; i++)
                {
                    if (strcmp(arg2, labeltable[i]) == 0)
                    {
                        flag = 0;
                        binary += i;
                    }
                }
                if (flag)
                {
                    exit(1);
                }
            }
        }
        else if (!strcmp(opcode, "sw"))
        {
            binary += (3 << 22);
            if (!isNumber(arg0) || !isNumber(arg1))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);
            int oprand1 = atoi(arg1);
            if (!between_0_8(oprand0) || !between_0_8(oprand1))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
            binary += (oprand1 << 16);
            if (isNumber(arg2))
            {
                int oprand2 = atoi(arg2);
                if (oprand2 >= 32768 || oprand2 < -32768)
                {
                    exit(1);
                }
                unsigned int field = (unsigned int)oprand2 & 0xFFFF;
                binary += field;
            }
            else
            {
                int flag = 1;
                for (int i = 0; i < labelcount; i++)
                {
                    if (strcmp(arg2, labeltable[i]) == 0)
                    {
                        flag = 0;
                        binary += i;
                    }
                }
                if (flag)
                {
                    exit(1);
                }
            }
        }
        else if (!strcmp(opcode, "beq"))
        {
            binary += (4 << 22);
            if (!isNumber(arg0) || !isNumber(arg1))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);
            int oprand1 = atoi(arg1);
            if (!between_0_8(oprand0) || !between_0_8(oprand1))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
            binary += (oprand1 << 16);
            if (isNumber(arg2))
            {
                int oprand2 = atoi(arg2);
                if (oprand2 >= 32768 || oprand2 < -32768)
                {
                    exit(1);
                }
                unsigned int field = (unsigned int)oprand2 & 0xFFFF;
                binary += field;
            }
            else
            {
                int flag = 1;
                for (int i = 0; i < labelcount; i++)
                {
                    if (strcmp(arg2, labeltable[i]) == 0)
                    {
                        flag = 0;
                        int oprand2 = i - 1 - current_address;
                        unsigned int field = (unsigned int)oprand2 & 0xFFFF;
                        binary += field;
                    }
                }
                if (flag)
                {
                    exit(1);
                }
            }
        }
        else if (!strcmp(opcode, "jalr"))
        {
            binary += (5 << 22);
            if (!isNumber(arg0) || !isNumber(arg1))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);
            int oprand1 = atoi(arg1);
            if (!between_0_8(oprand0) || !between_0_8(oprand1))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
            binary += (oprand1 << 16);
        }
        else if (!strcmp(opcode, "halt"))
        {
            binary += (6 << 22);
        }
        else if (!strcmp(opcode, "noop"))
        {
            binary += (7 << 22);
        }
        else if (!strcmp(opcode, ".fill"))
        {
            if (arg0[0] == '+' || arg0[0] == '-' ||
                (arg0[0] >= '0' && arg0[0] <= '9'))
            {
                char *endptr;
                errno = 0;
                long long value = strtoll(arg0, &endptr, 10);
                if (errno == ERANGE || endptr == arg0 || *endptr != '\0' ||
                    value < INT32_MIN || value > INT32_MAX)
                {
                    exit(1);
                }
                binary = (int)value;
            }
            else
            {
                int flag = 1;
                for (int i = 0; i < labelcount; i++)
                {
                    if (strcmp(arg0, labeltable[i]) == 0)
                    {
                        flag = 0;
                        binary += i;
                    }
                }
                if (flag)
                {
                    exit(1);
                }
            }
        }
        else if (!strcmp(opcode, "b"))
        {
            binary += (4 << 22);
            if (isNumber(arg0))
            {
                int oprand = atoi(arg0);
                if (oprand >= 32768 || oprand < -32768)
                {
                    exit(1);
                }
                unsigned int field = (unsigned int)oprand & 0xFFFF;
                binary += field;
            }
            else
            {
                int flag = 1;
                for (int i = 0; i < labelcount; i++)
                {
                    if (strcmp(arg0, labeltable[i]) == 0)
                    {
                        flag = 0;
                        int oprand2 = i - 1 - current_address;
                        unsigned int field = (unsigned int)oprand2 & 0xFFFF;
                        binary += field;
                    }
                }
                if (flag)
                {
                    exit(1);
                }
            }
        }
        else if (!strcmp(opcode, "jump"))
        {
            binary += (5 << 22);
            if (!isNumber(arg0))
            {
                exit(1);
            }
            int oprand0 = atoi(arg0);

            if (!between_0_8(oprand0))
            {
                exit(1);
            }
            binary += (oprand0 << 19);
        }
        else
        {
            exit(1);
        }

        /* here is an example of using printHexToFile. This will print a
           machine code word / number in the proper hex format to the output file */
        printHexToFile(outFilePtr, binary);
        current_address++;
    }
    return (0);
}

// Returns non-zero if the line contains only whitespace.
static int lineIsBlank(char *line)
{
    char whitespace[4] = {'\t', '\n', '\r', ' '};
    int nonempty_line = 0;
    for (int line_idx = 0; line_idx < strlen(line); ++line_idx)
    {
        int line_char_is_whitespace = 0;
        for (int whitespace_idx = 0; whitespace_idx < 4; ++whitespace_idx)
        {
            if (line[line_idx] == whitespace[whitespace_idx])
            {
                line_char_is_whitespace = 1;
                break;
            }
        }
        if (!line_char_is_whitespace)
        {
            nonempty_line = 1;
            break;
        }
    }
    return !nonempty_line;
}

// Exits 2 if file contains an empty line anywhere other than at the end of the file.
// Note calling this function rewinds inFilePtr.
static void checkForBlankLinesInCode(FILE *inFilePtr)
{
    char line[MAXLINELENGTH];
    int blank_line_encountered = 0;
    int address_of_blank_line = 0;
    rewind(inFilePtr);

    for (int address = 0; fgets(line, MAXLINELENGTH, inFilePtr) != NULL; ++address)
    {
        // Check for line too long
        if (strlen(line) >= MAXLINELENGTH - 1)
        {
            printf("error: line too long\n");
            exit(1);
        }

        // Check for blank line.
        if (lineIsBlank(line))
        {
            if (!blank_line_encountered)
            {
                blank_line_encountered = 1;
                address_of_blank_line = address;
            }
        }
        else
        {
            if (blank_line_encountered)
            {
                printf("Invalid Assembly: Empty line at address %d\n", address_of_blank_line);
                exit(2);
            }
        }
    }
    rewind(inFilePtr);
}

int between_0_8(int num)
{
    return (num >= 0 && num <= 7);
}
/*
 * NOTE: The code defined below is not to be modifed as it is implimented correctly.
 */

/*
 * Read and parse a line of the assembly-language file.  Fields are returned
 * in label, opcode, arg0, arg1, arg2 (these strings must have memory already
 * allocated to them).
 *
 * Return values:
 *     0 if reached end of file
 *     1 if all went well
 *
 * exit(1) if line is too long.
 */
int readAndParse(FILE *inFilePtr, char *label, char *opcode, char *arg0,
                 char *arg1, char *arg2)
{
    char line[MAXLINELENGTH];
    char *ptr = line;

    /* delete prior values */
    label[0] = opcode[0] = arg0[0] = arg1[0] = arg2[0] = '\0';

    /* read the line from the assembly-language file */
    if (fgets(line, MAXLINELENGTH, inFilePtr) == NULL)
    {
        /* reached end of file */
        return (0);
    }

    /* check for line too long */
    if (strlen(line) == MAXLINELENGTH - 1)
    {
        printf("error: line too long\n");
        exit(1);
    }

    // Ignore blank lines at the end of the file.
    if (lineIsBlank(line))
    {
        return 0;
    }

    /* is there a label? */
    ptr = line;
    if (sscanf(ptr, "%[^\t\n ]", label))
    {
        /* successfully read label; advance pointer over the label */
        ptr += strlen(label);
    }

    /*
     * Parse the rest of the line.  Would be nice to have real regular
     * expressions, but scanf will suffice.
     */
    sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r ]%*[\t\n\r ]%[^\t\n\r ]%*[\t\n\r ]%[^\t\n\r ]%*[\t\n\r ]%[^\t\n\r ]",
           opcode, arg0, arg1, arg2);

    return (1);
}

static inline int
isNumber(char *string)
{
    int num;
    char c;
    return ((sscanf(string, "%d%c", &num, &c)) == 1);
}

// Prints a machine code word in the proper hex format to the file
static inline void
printHexToFile(FILE *outFilePtr, int word)
{
    fprintf(outFilePtr, "0x%08X\n", word);
}

// Returns 1 if string ends with substr, 0 otherwise
static int
endsWith(char *string, char *substr)
{
    size_t stringLen = strlen(string);
    size_t substrLen = strlen(substr);
    if (stringLen < substrLen)
    {
        return 0; // string too short
    }
    char *stringEnd = string + stringLen - substrLen;
    if (strcmp(stringEnd, substr) == 0)
    {
        return 1;
    }
    return 0;
}
