// ulop_functions.h
//
// Summary:
//   Declares auxiliary functions used by updatelistofprimes.c.
//
// Description:
//   This header provides the public interface for the functions
//   implemented in ulop_functions.c, which support the internal
//   operation of the updatelistofprimes program.
//
//   It is intended for internal use and is not designed as a general-
//   purpose library interface.
//
// Provided Interface:
//   Declares a set of helper functions for processing and updating
//   prime number lists.
//
// Usage:
//   Include this header in source files that require access to the
//   internal update-related functions.
//
// Assumptions:
//   All inputs passed to the declared functions are assumed to be
//   validated by the calling code.
//
// Dependencies:
//   "commonfunctions.h" - Provides the Number type used by this interface
//
// Author:
//   Helder Lima


#ifndef ULOP_FUNCTIONS_H
#define ULOP_FUNCTIONS_H


#include "commonfunctions.h"


// FUNCTIONS


// Find the file of prime numbers in which the highest value is closest to the
// one requested.
// Save its name in filename array.
// Return the status corresponding to success or error.
//
Status_t findfile(const Number* const reference, char* const filename);


// Open the prime numbers file and copy the values into the primes array.
// Return the status corresponding to success or error.
// If there is no number to load, return a null status.
//
Status_t loadprimes(Number* list,
                    Number* const counter,
                    const char* const filename);


#endif // !ULOP_FUNCTIONS_H
