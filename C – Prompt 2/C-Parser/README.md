# C Data Parser

A modular C program that parses structured input (CSV or JSON-like format), validates fields, handles malformed data, and outputs processed results.

## Features

- **Multiple Format Support**: Parses both CSV and JSON-like formats
- **Field Validation**: Validates data types (string, int, float, bool)
- **Error Handling**: Gracefully handles malformed data and continues processing
- **Schema Support**: Optional schema file for field definitions and validation rules
- **Modular Design**: Separated into multiple source files for maintainability
- **Detailed Reporting**: Shows statistics and validation errors

## Project Structure

```
C-Parser/
├── main.c          # Main application entry point
├── parser.h/c      # CSV and JSON parsing logic
├── validator.h/c   # Field validation and type detection
├── data.h/c        # Data structures and dataset management
├── utils.h/c       # Utility functions (string manipulation, logging)
├── Makefile        # Build configuration
├── example.csv     # Example CSV input file
├── example.json    # Example JSON input file
├── schema.txt      # Example schema file
└── README.md       # This file
```

## Building

### Linux/macOS

```bash
make
```

### Windows

```bash
make
```

Or compile manually:
```bash
gcc -Wall -Wextra -std=c11 -pedantic -g main.c parser.c validator.c data.c utils.c -o parser.exe
```

## Usage

```bash
./parser [options] <input_file>
```

### Options

- `-f, --format <csv|json>` - Specify input format (auto-detected if not specified)
- `-s, --schema <file>` - Load schema from file
- `-h, --header` - CSV file has header row
- `-v, --verbose` - Show invalid records in output
- `-o, --output <file>` - Write output to file (default: stdout)
- `--help` - Show help message

### Examples

Parse CSV with header:
```bash
./parser example.csv -h
```

Parse JSON file:
```bash
./parser example.json -f json
```

Parse with schema validation:
```bash
./parser example.csv -h -s schema.txt
```

Show all records including invalid ones:
```bash
./parser example.csv -h -v
```

Save output to file:
```bash
./parser example.csv -h -v -o results.txt
```

## Input Formats

### CSV Format

The CSV parser supports:
- Comma-separated values
- Quoted fields (handles embedded commas and quotes)
- Escape sequences (`\`)
- Optional header row

Example:
```csv
name,age,email,active
John Doe,30,john.doe@example.com,true
Jane Smith,25,jane.smith@example.com,true
```

### JSON-like Format

The JSON parser supports simplified JSON objects (one per line):
- Key-value pairs
- String values (quoted)
- Number and boolean values (unquoted)
- Escape sequences in strings

Example:
```json
{"name":"John Doe","age":"30","email":"john.doe@example.com","active":"true"}
{"name":"Jane Smith","age":"25","email":"jane.smith@example.com","active":"true"}
```

## Schema File Format

Schema files define field types and validation rules:

```
# Comments start with #
# Format: name:type:required
name:string:true
age:int:true
email:string:true
active:bool:false
```

- **name**: Field name
- **type**: One of `string`, `int`, `float`, `bool`
- **required**: `true` or `false` (optional, defaults to `false`)

## Validation

The parser performs the following validations:

1. **Type Validation**: Checks if values match expected types
   - Integers: Valid integer format
   - Floats: Valid floating-point format
   - Booleans: `true`, `false`, `yes`, `no`, `1`, `0`
   - Strings: Length checks

2. **Required Fields**: Ensures required fields are not empty

3. **Field Count**: Validates number of fields matches schema (for CSV)

4. **Malformed Data Handling**: 
   - Continues processing after encountering errors
   - Reports errors for each invalid record
   - Tracks statistics (valid vs invalid records)

## Output

The program outputs:

1. **Statistics**:
   - Total records processed
   - Valid records count
   - Invalid records count
   - Schema information

2. **Records**:
   - Each record with field values
   - Validation status (VALID/INVALID)
   - Error messages for invalid fields
   - Line numbers for error tracking

## Error Handling

The parser handles various error conditions:

- **File I/O Errors**: Reports file open/read failures
- **Malformed Data**: Continues processing and reports errors
- **Type Mismatches**: Validates and reports type errors
- **Missing Fields**: Reports missing required fields
- **Invalid Format**: Handles syntax errors gracefully

## Example Output

```
[INFO] Parsing example.csv (format: CSV)
[INFO] Loaded schema with 4 fields

=== Dataset Statistics ===
Total Records: 6
Valid Records: 2
Invalid Records: 4
Schema Fields: 4

Schema:
  name: STRING (required)
  age: INT (required)
  email: STRING (required)
  active: BOOL (optional)
========================

=== Records ===
Record 1 (Line 2): VALID
  name: John Doe
  age: 30
  email: john.doe@example.com
  active: true

Record 2 (Line 3): VALID
  name: Jane Smith
  age: 25
  email: jane.smith@example.com
  active: true

Record 3 (Line 4): INVALID
  Error: Field 'age': Invalid integer: abc
  name: Bob Johnson
  age: abc [INVALID: Invalid integer: abc]
  email: bob@invalid
  active: false
...
```

## Requirements

- GCC compiler (or compatible C compiler)
- Make (optional, for using Makefile)
- C11 standard support

## Limitations

- Maximum 1000 records per file
- Maximum 32 fields per record
- Maximum 256 characters per field
- Simplified JSON parser (one object per line, no nested structures)
- Basic email validation (checks for @ and .)

## Testing

Run the test examples:

```bash
make test
```

This will parse both example.csv and example.json files and display the results.

## Cleanup

To remove build artifacts:

```bash
make clean
```
