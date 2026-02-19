# updatelistofprimes

`updatelistofprimes` is a command-line program written in C that updates
existing lists of prime numbers by extending them up to a specified limit.

Instead of generating prime lists from scratch, this program reuses previously
generated lists and calculates only the missing prime numbers when possible.

---

## Description

The program reads an existing log file that describes the available prime lists
and selects the most suitable one to extend. It then calculates the missing
prime numbers up to the requested limit and saves a new updated list.

This approach avoids unnecessary recomputation and improves efficiency when
working with large prime lists.

---

## Usage

```
updatelistofprimes <limit> [--file-name]
```

### Parameters

* `<limit>`
  A positive integer greater than zero and smaller than the maximum value
  supported by the `Number` type defined in `commonfunctions.h`.

* `--file-name` (optional)
  If provided, the output file name will include the limit value.

---

## Examples

### Without `--file-name`

```bash
updatelistofprimes 500
```

Output file:

```
lists/list_of_primes.txt
```

---

### With `--file-name`

```bash
updatelistofprimes 500 --file-name
```

Output file:

```
lists/list_of_primes_up_to_500.txt
```

---

## Directory Structure

The program must be executed in a directory containing the following structure:

```
updatelistofprimes/
├── lists/
└── logs/
```

### lists/

Contains prime number list files.

### logs/

Contains log files used by the program, including:

* `log`: registry of existing prime lists

* `primelog`: record of the largest prime number found

---

## Input Log File

Before execution, the file `logs/log` must exist.

This file contains the registry of all prime lists stored in `lists/`.
The program uses this information to determine which list is closest to the
requested limit.

The file `log` is not modified by `updatelistofprimes`.
It must be managed by another program.

The program assumes that this file is consistent with the content of `lists/`.

---

## Output File Format

Each prime list file follows this structure:

- Line 1:  
  Contains the total number of primes and the largest prime found, using the
  format:

```

quantity=<count>,last=<largest_prime>

```

- Line 2 onward:  
One prime number per line.

Example:

```

quantity=95,last=499
2
3
5
7
11
...

```

---

## Behavior

* If an existing list already contains all primes up to the requested limit, the
program:

  * Displays an informative message
  * Performs no computation
  * Exits with a non-zero return code

* If a suitable list is found:

  * Only the missing primes are calculated
  * A new updated list is generated

* The largest prime found is stored in:

```
logs/primelog
```

---

## Error Handling

Any error during execution is reported to the user.

In case of failure:

* The program stops immediately
* An error message is displayed
* A non-zero exit code is returned

---

## Dependencies

### Standard Libraries

This project mainly uses standard C libraries.

### Project Headers

- `commonfunctions.h`  
  Provides the `Number` type and shared utility functions.

- `ulop_functions.h`
  Provides specific functions used by this program.

### Platform-Specific Library

- `direct.h`  
  Used for directory handling on Windows systems.

---

## Examples Directory

Some example prime lists and logs are stored in:

```
lists/examples/

logs/examples/
```

These files are provided for demonstration and testing purposes.

All other generated files inside `lists/` and `logs/` are ignored by Git.

---

## Status

✔ Complete  
✔ Stable  
✔ Ready for integration into larger projects

---

## License

This project is licensed under the MIT License.

See the `LICENSE` file for details.

---

## Author

Helder Lima
