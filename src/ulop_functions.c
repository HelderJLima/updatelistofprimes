// ulop_functions.c
//
// Summary:
//   Implements program-specific functions used by updatelistofprimes.c.
//
// Description:
//   This module provides specialized functionality required by the
//   updatelistofprimes program for locating, analyzing, and updating
//   existing prime number lists.
//
//   It is designed as an internal, self-contained component and is not
//   intended for direct use by external applications.
//
// Interface:
//   This source file implements the interface declared in
//   ulop_functions.h.
//
// Assumptions:
//   All inputs are assumed to be valid and properly validated by the
//   calling code.
//
// Dependencies:
//   "ulop_functions.h"
//   "commonfunctions.h"  - Common utility functions and type definitions
//   <ctype.h>
//   <stdio.h>
//   <stdlib.h>
//   <string.h>
//
// Author:
//   Helder Lima


#include "ulop_functions.h"
#include "commonfunctions.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Prototypes of auxiliary functions
Status_t createfilename(char* const, const Number* const, const char* const);
Status_t getnearestvalue(Number* const,
                         const Number* const,
                         const Number,
                         FILE*);
Status_t getparameters(Number* const, Number* const, FILE*);
Status_t getquantity(Number* const, FILE*);


// MAIN FUNCTIONS


Status_t findfile(const Number* const reference, char* const filename)
{
    Number firstnumber = 0;
    Number linesnumber = 0;
    Number nearest = 0;
    FILE* logfile = NULL;
    Status_t status = NULL_STATUS;

    logfile = fopen(LOG_FILE_NAME, "r");

    if (!logfile)
        return FILE_ERROR;

    // Get the first number and the number of lines
    status = getparameters(&firstnumber, &linesnumber, logfile);

    if (status < 0)
    {
        fclose(logfile);

        return status;
    }

    if (linesnumber > 0)
    {
        // Find the nearest value
        status = getnearestvalue(&nearest, reference, linesnumber, logfile);

        if (status < 0)
        {
            fclose(logfile);

            return status;
        }
    }

    fclose(logfile);

    // Choose the appropriate name form
    if (nearest == 0 && (firstnumber > *reference || firstnumber == 0))
    {
        // One or two lists with more numbers than necessary
        if (linesnumber == 0)

            status = createfilename(filename, NULL, "S");

        else
            status = createfilename(filename, NULL, "G");

        return (status < 0) ? status : NO_UPDATE_STATUS;
    }
    else if (firstnumber == *reference || nearest == *reference)
    {
        // There is already a list with the desired numbers
        if (firstnumber == *reference)

            status = createfilename(filename, NULL, "S");

        else
            status = createfilename(filename, reference, "L");

        return (status < 0) ? status : NO_UPDATE_STATUS;
    }
    else if (firstnumber > *reference || firstnumber == 0)
    {
        // Use file with name in long form
        status = createfilename(filename, &nearest, "L");
    }
    else if (nearest == 0)
    {
        // Use file with name in short form
        status = createfilename(filename, &firstnumber, "S");
    }
    else
    {
        // Decide between the two file formats
        if (firstnumber >= nearest)

            status = createfilename(filename, &firstnumber, "S");

        else
            status = createfilename(filename, &nearest, "L");
    }

    return (status < 0) ? status : SUCCESS;
}


Status_t loadprimes(Number* list,
                    Number* const counter,
                    const char* const filename)
{
    char line[MAX_FILE_LINE_SIZE];
    char* check = NULL;
    Number count = 0;
    FILE* file = NULL;
    Status_t status = NULL_STATUS;

    file = fopen(filename, "r");

    if (!file)
        return FILE_ERROR;

    // Read the header line
    status = getquantity(counter, file);

    if (status < 0)
    {
        fclose(file);

        return status;
    }

    count = *counter;

    // Read prime numbers from file and save them to list
    while (count--)
    {
        check = fgets(line, MAX_FILE_LINE_SIZE, file);

        if (!check)
        {
            fclose(file);

            return FILE_ERROR;
        }

        *list++ = strtoNumber(line);
    }

    fclose(file);

    return (*counter == 0) ? NULL_STATUS : SUCCESS;
}


// AUXILIARY FUNCTIONS


// Construct the file name used by the findfile function.
// The mode parameter must contain a string indicating one of three file name
// formats:
//
// S - file name in short format, without an appended number;
// L - file name in long format, with an appended number;
// G - file name in a generic format, simulating any number.
// 
//  Return the status corresponding to success or error.
//
Status_t createfilename(char* const filename,
                        const Number* const value,
                        const char* const mode)
{
    char number[MAX_NUMBER_SIZE];
    Status_t status = NULL_STATUS;

    if (strcmp(mode, "S") == 0)                 // Short format
    {
        strcat(filename, FILE_NAME_SHORT);

        strcat(filename, FILE_EXTENSION);
    }
    else if (strcmp(mode, "L") == 0)            // Long format
    {
        status = Numbertostr(number, value);

        if (status < 0)
            return WRITING_ERROR;

        strcat(filename, FILE_NAME_LONG);

        strcat(filename, number);

        strcat(filename, FILE_EXTENSION);
    }
    else if (strcmp(mode, "G") == 0)            // Generic format
    {
        strcat(filename, FILE_NAME_LONG);

        strcat(filename, "<number>");

        strcat(filename, FILE_EXTENSION);
    }
    else
        return FORMAT_ERROR;

    return SUCCESS;
}


// Find the value in the log file record that is closest to, but not greater
// than, the reference value provided for lookup.
// It should be used immediately after the getparameters function.
// Return the status corresponding to success or error.
//
Status_t getnearestvalue(Number* const value,
                         const Number* const reference,
                         const Number linesnumber,
                         FILE* stream)
{
    Number linenum;
    Number nearest = 0;
    Number test = 0;
    char* check = NULL;
    char* num = NULL;
    char line[MAX_FILE_LINE_SIZE];

    linenum = linesnumber;

    // Find the nearest number
    while (test <= *reference && linenum--)
    {
        nearest = test;

        check = fgets(line, MAX_FILE_LINE_SIZE, stream);

        if (!check)
            return FILE_ERROR;

        // Get a number
        num = strtok(line, ",");

        if (!num)
            return FORMAT_ERROR;

        test = strtoNumber(num);

        if (test == 0)
            return FORMAT_ERROR;
    }

    if (++linenum == 0 && test <= *reference)
        nearest = test;

    *value = nearest;

    return SUCCESS;
}


// Get from the log file the first value listed and the number of lines of
// records of files with the name according to the form that has a reference
// number.
// Return the status corresponding to success or error.
// If both numbers obtained are zero, return a null status.
//
Status_t getparameters(Number* const firstnumber,
                       Number* const linesnumber,
                       FILE* stream)
{
    char* check = NULL;
    char line[MAX_FILE_LINE_SIZE];

    // Read the first line and get the number
    check = fgets(line, MAX_FILE_LINE_SIZE, stream);

    if (!check)
        return FILE_ERROR;

    *firstnumber = strtoNumber(line);

    // Get the number of lines
    check = fgets(line, MAX_FILE_LINE_SIZE, stream);

    if (!check)
        return FILE_ERROR;

    *linesnumber = strtoNumber(line);

    if (*firstnumber == 0 && *linesnumber == 0)
        return NULL_STATUS;

    return SUCCESS;
}


// Read the header line of the prime numbers file and get the number of
// numbers.
// Return the status corresponding to success or error.
//
Status_t getquantity(Number* const quantity, FILE* stream)
{
    char line[MAX_FILE_LINE_SIZE];
    char* check = NULL;
    char* number = NULL;

    // Read the header line
    check = fgets(line, MAX_FILE_LINE_SIZE, stream);

    if (!check)
        return FILE_ERROR;

    // Search for the number of primes
    number = strstr(line, HEADER_LINE_PT1);

    if (number == NULL || number != line)
        return FORMAT_ERROR;

    // Move the pointer to the expected position of the number
    number += strlen(HEADER_LINE_PT1);

    if (!isdigit(*number))
        return FORMAT_ERROR;

    *quantity = strtoNumber(number);

    return SUCCESS;
}
