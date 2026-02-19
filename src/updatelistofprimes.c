// updatelistofprimes.c
//
// Summary:
//   Updates an existing list of prime numbers based on a numeric limit
//   provided via the command line.
//
// Description:
//   This program searches a predefined directory for existing prime
//   number lists. If a suitable list is found, it is updated to include
//   all prime numbers up to the specified limit and saved in the same
//   location.
//
//   If no list is available for updating, the program reports the
//   situation and terminates without performing any operation.
//   Likewise, if one or more existing lists already cover all prime
//   numbers up to the specified limit, no update is performed.
//
//   The program is intended to serve as a helper tool for other
//   applications that work with prime numbers.
//
// Usage:
//   updatelistofprimes <limit> [--file-name]
//
//   <limit> must be a positive integer greater than zero and smaller
//   than the maximum value supported by the Number type, defined in
//   commonfunctions.h.
//
// Options:
//   --file-name
//     Appends the limit value to the output file name.
//
// Output:
//   The updated prime number list is saved in the same directory as
//   the existing lists.
//
//   The largest prime number found during execution is stored in a log
//   file for later use by other applications.
//
// Dependencies:
//   "commonfunctions.h"  - Common utility functions and type definitions
//   "ulop_functions.h"   - Program-specific update and list operations
//   <stdio.h>
//   <stdlib.h>
//
// Author:
//   Helder Lima


#include "commonfunctions.h"
#include "ulop_functions.h"

#include <stdio.h>
#include <stdlib.h>


int main(int argc, char* argv[])
{
    Number counter = 0;
    Number listsize = 0;
    Number number = 0;
    Number testnumber = 0;
    Number* primeslist = NULL;
    char filename[MAX_FILE_NAME_SIZE] = "";
    char sourcefile[MAX_FILE_NAME_SIZE] = "";
    Mode_t mode = NULL_MODE;
    Status_t status = NULL_STATUS;

    // Read the commands and save the entered number
    if (argc > 1)

        mode = readcommands(argv, &number);

    else
    {
        printf("\nupdatelistofprimes: error with argument format\n");

        return -1;
    }

    if (mode < 0)
    {
        printf("\nupdatelistofprimes: error with argument format\n");

        return -2;
    }

    // Determine the output file name format
    if (mode == UPDTNUM || mode == NEWNUM)

        status = getfilename(filename, &number);

    else if (mode == UPDTNONUM || mode == NEWNONUM)

        status = getfilename(filename, NULL);

    else
    {
        printf("\nupdatelistofprimes: command error (%d)\n", mode);

        return -3;
    }

    if (status < 0)
    {
        printf("\nupdatelistofprimes: error with file name (%d)\n", status);

        return -4;
    }

    // Find the file with the largest prime number
    status = findfile(&number, sourcefile);

    if (status < 0 && status != NO_UPDATE_STATUS)
    {
        printf("\nupdatelistofprimes: error searching for source file (%d)\n",
               status);

        return -5;
    }
    else if (status == NO_UPDATE_STATUS)
    {
        printf("\nupdatelistofprimes: there's no need to update the lists of "
               "prime numbers.\n"
               "\nThe desired value can be found in a list with a name like:"
               "\n\n\'%s\'\n", sourcefile);

        return -6;
    }

    // Create an array for prime numbers
    primeslist = makeprimesarray(number);

    if (!primeslist)
    {
        printf("\nupdatelistofprimes: error "
               "allocating array of prime numbers\n");

        return -7;
    }

    // Load the prime numbers into the array
    status = loadprimes(primeslist, &counter, sourcefile);

    if (status < 0)
    {
        printf("\nupdatelistofprimes: error loading prime numbers (%d)\n",
               status);

        printf("\ncheck the list \'%s\'\n", sourcefile);

        free(primeslist);

        return -8;
    }

    // Test from the last value in the list
    testnumber = 1 + primeslist[counter - 1];

    if (testnumber > number)
    {
        printf("\nupdatelistofprimes: the desired list of "
               "prime numbers already exists:\n\n%s\n", sourcefile);

        free(primeslist);

        return -9;
    }

    // Test the primality of numbers
    while (testnumber <= number)
    {
        if (isprime(testnumber, primeslist))
            primeslist[counter++] = testnumber;

        testnumber++;
    }

    printf("\nCreating file with prime numbers...\n");

    // Save the list of prime numbers to the output file
    status = savelist(primeslist, counter, filename);

    if (status == SUCCESS)
    {
        // Show the output file path to the user
        status = showpath(filename);

        // Non-critical error
        if (status < 0)
            printf("\nupdatelistofprimes: error showing path (%d)\n", status);
    }
    else
    {
        printf("\nupdatelistofprimes: error creating file (%d)\n", status);

        free(primeslist);

        return -10;
    }

    // Save the largest prime number found to a log file
    status = saveprimeinlog(primeslist[counter - 1]);

    if (status < 0)
    {
        printf("\nupdatelistofprimes: error saving log (%d)\n", status);

        free(primeslist);

        return -11;
    }

    free(primeslist);

    return 0;
}
