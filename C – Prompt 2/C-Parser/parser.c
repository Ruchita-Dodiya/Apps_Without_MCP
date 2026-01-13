#include "parser.h"
#include "validator.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

input_format_t detect_format(const char *filename) {
    if (filename == NULL) {
        return FORMAT_UNKNOWN;
    }
    
    const char *ext = strrchr(filename, '.');
    if (ext == NULL) {
        return FORMAT_UNKNOWN;
    }
    
    ext++; // Skip the dot
    
    char lower[16];
    strncpy(lower, ext, sizeof(lower) - 1);
    lower[sizeof(lower) - 1] = '\0';
    to_lowercase(lower);
    
    if (strcmp(lower, "csv") == 0) {
        return FORMAT_CSV;
    } else if (strcmp(lower, "json") == 0) {
        return FORMAT_JSON;
    }
    
    return FORMAT_UNKNOWN;
}

int parse_csv_line(const char *line, int line_num, record_t *record, 
                   const dataset_t *dataset, bool is_header) {
    if (line == NULL || record == NULL) {
        return -1;
    }
    
    memset(record, 0, sizeof(record_t));
    record->line_number = line_num;
    record->is_valid = true;
    
    const char *pos = line;
    int field_idx = 0;
    char field_value[MAX_FIELD_LEN];
    int value_idx = 0;
    bool in_quotes = false;
    bool escape_next = false;
    
    while (*pos && field_idx < MAX_FIELDS) {
        char c = *pos;
        
        if (escape_next) {
            if (value_idx < MAX_FIELD_LEN - 1) {
                field_value[value_idx++] = c;
            }
            escape_next = false;
            pos++;
            continue;
        }
        
        if (c == '\\') {
            escape_next = true;
            pos++;
            continue;
        }
        
        if (c == '"') {
            in_quotes = !in_quotes;
            pos++;
            continue;
        }
        
        if (!in_quotes && c == ',') {
            // End of field
            field_value[value_idx] = '\0';
            trim_whitespace(field_value);
            
            if (field_idx < MAX_FIELDS) {
                strncpy(record->fields[field_idx].value, field_value, 
                       MAX_FIELD_LEN - 1);
                record->fields[field_idx].value[MAX_FIELD_LEN - 1] = '\0';
                record->fields[field_idx].detected_type = detect_field_type(field_value);
                record->fields[field_idx].is_valid = true;
                field_idx++;
            }
            
            value_idx = 0;
            pos++;
            continue;
        }
        
        if (value_idx < MAX_FIELD_LEN - 1) {
            field_value[value_idx++] = c;
        }
        pos++;
    }
    
    // Handle last field
    if (value_idx > 0 || field_idx == 0) {
        field_value[value_idx] = '\0';
        trim_whitespace(field_value);
        
        if (field_idx < MAX_FIELDS) {
            strncpy(record->fields[field_idx].value, field_value, 
                   MAX_FIELD_LEN - 1);
            record->fields[field_idx].value[MAX_FIELD_LEN - 1] = '\0';
            record->fields[field_idx].detected_type = detect_field_type(field_value);
            record->fields[field_idx].is_valid = true;
            field_idx++;
        }
    }
    
    record->field_count = field_idx;
    
    if (is_header) {
        // This is a header line, create schema
        for (int i = 0; i < field_idx; i++) {
            dataset_add_schema((dataset_t *)dataset, record->fields[i].value, 
                             FIELD_TYPE_STRING, false);
        }
        return 0;
    }
    
    // Validate record
    validate_record(record, dataset);
    
    return 0;
}

int parse_csv(const char *filename, dataset_t *dataset, bool has_header) {
    if (filename == NULL || dataset == NULL) {
        log_error("parse_csv: NULL parameter");
        return -1;
    }
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        log_error("parse_csv: Failed to open file: %s", filename);
        return -1;
    }
    
    char line[4096];
    int line_num = 0;
    bool header_processed = false;
    
    while (fgets(line, sizeof(line), file) != NULL) {
        line_num++;
        
        // Remove newline
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        if (len > 1 && line[len - 2] == '\r') {
            line[len - 2] = '\0';
        }
        
        // Skip empty lines
        if (is_empty_string(line)) {
            continue;
        }
        
        record_t record;
        
        if (has_header && !header_processed) {
            if (parse_csv_line(line, line_num, &record, dataset, true) != 0) {
                log_error("parse_csv: Failed to parse header at line %d", line_num);
                fclose(file);
                return -1;
            }
            header_processed = true;
            continue;
        }
        
        if (parse_csv_line(line, line_num, &record, dataset, false) != 0) {
            log_error("parse_csv: Failed to parse line %d", line_num);
            continue; // Continue processing other lines
        }
        
        dataset_add_record(dataset, &record);
    }
    
    fclose(file);
    return 0;
}

int parse_json_line(const char *line, int line_num, record_t *record,
                    const dataset_t *dataset) {
    if (line == NULL || record == NULL) {
        return -1;
    }
    
    memset(record, 0, sizeof(record_t));
    record->line_number = line_num;
    record->is_valid = true;
    
    const char *pos = skip_whitespace(line);
    
    // Skip opening brace
    if (*pos == '{') {
        pos++;
    } else {
        snprintf(record->error_msg, sizeof(record->error_msg), 
                "Expected '{' at start of JSON object");
        record->is_valid = false;
        return -1;
    }
    
    pos = skip_whitespace(pos);
    int field_idx = 0;
    
    while (*pos && *pos != '}' && field_idx < MAX_FIELDS) {
        pos = skip_whitespace(pos);
        
        // Parse key
        if (*pos != '"') {
            snprintf(record->error_msg, sizeof(record->error_msg),
                    "Expected '\"' for key at position %ld", (long)(pos - line));
            record->is_valid = false;
            return -1;
        }
        
        pos++; // Skip opening quote
        char key[MAX_FIELD_LEN];
        int key_idx = 0;
        
        while (*pos && *pos != '"' && key_idx < MAX_FIELD_LEN - 1) {
            if (*pos == '\\') {
                pos++;
                if (*pos) {
                    key[key_idx++] = *pos++;
                }
            } else {
                key[key_idx++] = *pos++;
            }
        }
        key[key_idx] = '\0';
        
        if (*pos != '"') {
            snprintf(record->error_msg, sizeof(record->error_msg),
                    "Unterminated key string");
            record->is_valid = false;
            return -1;
        }
        pos++; // Skip closing quote
        
        pos = skip_whitespace(pos);
        if (*pos != ':') {
            snprintf(record->error_msg, sizeof(record->error_msg),
                    "Expected ':' after key");
            record->is_valid = false;
            return -1;
        }
        pos++; // Skip colon
        
        pos = skip_whitespace(pos);
        
        // Parse value
        char value[MAX_FIELD_LEN];
        int value_idx = 0;
        
        if (*pos == '"') {
            // String value
            pos++; // Skip opening quote
            while (*pos && *pos != '"' && value_idx < MAX_FIELD_LEN - 1) {
                if (*pos == '\\') {
                    pos++;
                    if (*pos) {
                        value[value_idx++] = *pos++;
                    }
                } else {
                    value[value_idx++] = *pos++;
                }
            }
            value[value_idx] = '\0';
            if (*pos == '"') {
                pos++;
            }
        } else {
            // Non-string value (number, boolean, null)
            while (*pos && *pos != ',' && *pos != '}' && 
                   !is_whitespace(*pos) && value_idx < MAX_FIELD_LEN - 1) {
                value[value_idx++] = *pos++;
            }
            value[value_idx] = '\0';
            trim_whitespace(value);
        }
        
        // Find matching schema field
        int schema_idx = -1;
        for (int i = 0; i < dataset->schema_count; i++) {
            if (strcmp(dataset->schema[i].name, key) == 0) {
                schema_idx = i;
                break;
            }
        }
        
        if (schema_idx >= 0 && field_idx < MAX_FIELDS) {
            strncpy(record->fields[schema_idx].value, value, MAX_FIELD_LEN - 1);
            record->fields[schema_idx].value[MAX_FIELD_LEN - 1] = '\0';
            record->fields[schema_idx].detected_type = detect_field_type(value);
            record->fields[schema_idx].is_valid = true;
            if (schema_idx >= field_idx) {
                field_idx = schema_idx + 1;
            }
        }
        
        pos = skip_whitespace(pos);
        if (*pos == ',') {
            pos++;
        } else if (*pos != '}') {
            // Malformed JSON
            snprintf(record->error_msg, sizeof(record->error_msg),
                    "Expected ',' or '}' after value");
            record->is_valid = false;
            return -1;
        }
    }
    
    record->field_count = field_idx;
    
    // Validate record
    validate_record(record, dataset);
    
    return 0;
}

int parse_json(const char *filename, dataset_t *dataset) {
    if (filename == NULL || dataset == NULL) {
        log_error("parse_json: NULL parameter");
        return -1;
    }
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        log_error("parse_json: Failed to open file: %s", filename);
        return -1;
    }
    
    char line[4096];
    int line_num = 0;
    
    while (fgets(line, sizeof(line), file) != NULL) {
        line_num++;
        
        // Remove newline
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        if (len > 1 && line[len - 2] == '\r') {
            line[len - 2] = '\0';
        }
        
        // Skip empty lines and comments
        trim_whitespace(line);
        if (is_empty_string(line) || line[0] == '#') {
            continue;
        }
        
        record_t record;
        if (parse_json_line(line, line_num, &record, dataset) != 0) {
            log_error("parse_json: Failed to parse line %d: %s", 
                     line_num, record.error_msg);
            // Still add the record to show the error
        }
        
        dataset_add_record(dataset, &record);
    }
    
    fclose(file);
    return 0;
}
