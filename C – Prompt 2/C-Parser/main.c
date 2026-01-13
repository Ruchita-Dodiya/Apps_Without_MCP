#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"
#include "parser.h"
#include "validator.h"
#include "utils.h"

static void print_usage(const char *program_name) {
    printf("Usage: %s [options] <input_file>\n", program_name);
    printf("\nOptions:\n");
    printf("  -f, --format <csv|json>  Specify input format (auto-detected if not specified)\n");
    printf("  -s, --schema <file>      Load schema from file\n");
    printf("  -h, --header             CSV file has header row\n");
    printf("  -v, --verbose            Show invalid records in output\n");
    printf("  -o, --output <file>      Write output to file (default: stdout)\n");
    printf("  --help                   Show this help message\n");
    printf("\nExamples:\n");
    printf("  %s data.csv -h\n", program_name);
    printf("  %s data.json -f json\n", program_name);
    printf("  %s data.csv -h -v -o results.txt\n", program_name);
}

static int load_schema_from_file(const char *filename, dataset_t *dataset) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        log_error("Failed to open schema file: %s", filename);
        return -1;
    }
    
    char line[512];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Remove newline
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        
        trim_whitespace(line);
        if (is_empty_string(line) || line[0] == '#') {
            continue;
        }
        
        // Parse schema line: name:type:required
        char name[MAX_FIELD_LEN];
        char type_str[32];
        char required_str[32];
        
        int count = sscanf(line, "%255[^:]:%31[^:]:%31s", name, type_str, required_str);
        if (count < 2) {
            log_error("Invalid schema line: %s", line);
            continue;
        }
        
        field_type_t type = FIELD_TYPE_STRING;
        to_lowercase(type_str);
        if (strcmp(type_str, "int") == 0) {
            type = FIELD_TYPE_INT;
        } else if (strcmp(type_str, "float") == 0) {
            type = FIELD_TYPE_FLOAT;
        } else if (strcmp(type_str, "bool") == 0) {
            type = FIELD_TYPE_BOOL;
        } else if (strcmp(type_str, "string") == 0) {
            type = FIELD_TYPE_STRING;
        }
        
        bool required = false;
        if (count >= 3) {
            to_lowercase(required_str);
            required = (strcmp(required_str, "true") == 0 || 
                      strcmp(required_str, "1") == 0 ||
                      strcmp(required_str, "yes") == 0);
        }
        
        dataset_add_schema(dataset, name, type, required);
    }
    
    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    const char *input_file = NULL;
    input_format_t format = FORMAT_UNKNOWN;
    const char *schema_file = NULL;
    bool has_header = false;
    bool verbose = false;
    const char *output_file = NULL;
    FILE *output = stdout;
    
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--header") == 0) {
            has_header = true;
        } else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--format") == 0) {
            if (i + 1 >= argc) {
                log_error("Format option requires a value");
                return 1;
            }
            i++;
            to_lowercase(argv[i]);
            if (strcmp(argv[i], "csv") == 0) {
                format = FORMAT_CSV;
            } else if (strcmp(argv[i], "json") == 0) {
                format = FORMAT_JSON;
            } else {
                log_error("Unknown format: %s", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--schema") == 0) {
            if (i + 1 >= argc) {
                log_error("Schema option requires a file path");
                return 1;
            }
            schema_file = argv[++i];
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose = true;
        } else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            if (i + 1 >= argc) {
                log_error("Output option requires a file path");
                return 1;
            }
            output_file = argv[++i];
        } else if (argv[i][0] != '-') {
            input_file = argv[i];
        }
    }
    
    if (input_file == NULL) {
        log_error("No input file specified");
        print_usage(argv[0]);
        return 1;
    }
    
    // Auto-detect format if not specified
    if (format == FORMAT_UNKNOWN) {
        format = detect_format(input_file);
        if (format == FORMAT_UNKNOWN) {
            log_error("Could not detect file format. Please specify with -f option");
            return 1;
        }
    }
    
    // Open output file if specified
    if (output_file != NULL) {
        output = fopen(output_file, "w");
        if (output == NULL) {
            log_error("Failed to open output file: %s", output_file);
            return 1;
        }
    }
    
    // Initialize dataset
    dataset_t dataset;
    dataset_init(&dataset);
    
    // Load schema if provided
    if (schema_file != NULL) {
        if (load_schema_from_file(schema_file, &dataset) != 0) {
            log_error("Failed to load schema");
            if (output != stdout) {
                fclose(output);
            }
            return 1;
        }
        log_info("Loaded schema with %d fields", dataset.schema_count);
    }
    
    // Parse input file
    log_info("Parsing %s (format: %s)", input_file, 
             format == FORMAT_CSV ? "CSV" : "JSON");
    
    int result = 0;
    if (format == FORMAT_CSV) {
        result = parse_csv(input_file, &dataset, has_header);
    } else if (format == FORMAT_JSON) {
        result = parse_json(input_file, &dataset);
    }
    
    if (result != 0) {
        log_error("Failed to parse input file");
        if (output != stdout) {
            fclose(output);
        }
        return 1;
    }
    
    // Redirect stdout to output file for printing
    FILE *old_stdout = stdout;
    stdout = output;
    
    // Print results
    dataset_print_stats(&dataset);
    dataset_print_records(&dataset, verbose);
    
    // Restore stdout
    stdout = old_stdout;
    
    // Cleanup
    dataset_cleanup(&dataset);
    if (output != stdout) {
        fclose(output);
        log_info("Results written to %s", output_file);
    }
    
    return 0;
}
