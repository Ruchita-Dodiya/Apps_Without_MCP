#ifndef PARSER_H
#define PARSER_H

#include "data.h"

typedef enum {
    FORMAT_CSV,
    FORMAT_JSON,
    FORMAT_UNKNOWN
} input_format_t;

/**
 * Detect input format from file extension or content
 */
input_format_t detect_format(const char *filename);

/**
 * Parse CSV file
 */
int parse_csv(const char *filename, dataset_t *dataset, bool has_header);

/**
 * Parse JSON-like file (simplified JSON parser)
 */
int parse_json(const char *filename, dataset_t *dataset);

/**
 * Parse a single CSV line
 */
int parse_csv_line(const char *line, int line_num, record_t *record, 
                   const dataset_t *dataset, bool is_header);

/**
 * Parse a single JSON object line
 */
int parse_json_line(const char *line, int line_num, record_t *record,
                    const dataset_t *dataset);

#endif /* PARSER_H */
