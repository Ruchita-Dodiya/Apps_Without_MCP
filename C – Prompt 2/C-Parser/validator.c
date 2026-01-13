#include "validator.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

field_type_t detect_field_type(const char *value) {
    if (value == NULL || strlen(value) == 0) {
        return FIELD_TYPE_UNKNOWN;
    }
    
    // Try boolean first
    char lower[MAX_FIELD_LEN];
    strncpy(lower, value, MAX_FIELD_LEN - 1);
    lower[MAX_FIELD_LEN - 1] = '\0';
    to_lowercase(lower);
    
    if (strcmp(lower, "true") == 0 || strcmp(lower, "false") == 0 ||
        strcmp(lower, "yes") == 0 || strcmp(lower, "no") == 0 ||
        strcmp(lower, "1") == 0 || strcmp(lower, "0") == 0) {
        return FIELD_TYPE_BOOL;
    }
    
    // Try integer
    char *endptr;
    errno = 0;
    long int_val = strtol(value, &endptr, 10);
    if (errno == 0 && *endptr == '\0' && int_val >= INT_MIN && int_val <= INT_MAX) {
        return FIELD_TYPE_INT;
    }
    
    // Try float
    errno = 0;
    double float_val = strtod(value, &endptr);
    if (errno == 0 && *endptr == '\0' && float_val != 0.0) {
        // Check if it's actually a float (has decimal point)
        if (strchr(value, '.') != NULL || strchr(value, 'e') != NULL || 
            strchr(value, 'E') != NULL) {
            return FIELD_TYPE_FLOAT;
        }
    }
    
    // Default to string
    return FIELD_TYPE_STRING;
}

bool validate_int(const char *value, int *result) {
    if (value == NULL) {
        return false;
    }
    
    char *endptr;
    errno = 0;
    long int_val = strtol(value, &endptr, 10);
    
    if (errno != 0 || *endptr != '\0' || int_val < INT_MIN || int_val > INT_MAX) {
        return false;
    }
    
    if (result != NULL) {
        *result = (int)int_val;
    }
    return true;
}

bool validate_float(const char *value, double *result) {
    if (value == NULL) {
        return false;
    }
    
    char *endptr;
    errno = 0;
    double float_val = strtod(value, &endptr);
    
    if (errno != 0 || *endptr != '\0') {
        return false;
    }
    
    if (result != NULL) {
        *result = float_val;
    }
    return true;
}

bool validate_bool(const char *value, bool *result) {
    if (value == NULL) {
        return false;
    }
    
    char lower[MAX_FIELD_LEN];
    strncpy(lower, value, MAX_FIELD_LEN - 1);
    lower[MAX_FIELD_LEN - 1] = '\0';
    to_lowercase(lower);
    trim_whitespace(lower);
    
    if (strcmp(lower, "true") == 0 || strcmp(lower, "yes") == 0 || 
        strcmp(lower, "1") == 0) {
        if (result != NULL) {
            *result = true;
        }
        return true;
    }
    
    if (strcmp(lower, "false") == 0 || strcmp(lower, "no") == 0 || 
        strcmp(lower, "0") == 0) {
        if (result != NULL) {
            *result = false;
        }
        return true;
    }
    
    return false;
}

bool validate_email(const char *value) {
    if (value == NULL) {
        return false;
    }
    
    size_t len = strlen(value);
    if (len < 3 || len > 254) {
        return false;
    }
    
    // Simple email validation: must contain @ and .
    const char *at_pos = strchr(value, '@');
    if (at_pos == NULL || at_pos == value || at_pos == value + len - 1) {
        return false;
    }
    
    const char *dot_pos = strchr(at_pos, '.');
    if (dot_pos == NULL || dot_pos == at_pos + 1 || dot_pos == value + len - 1) {
        return false;
    }
    
    return true;
}

bool validate_field(const field_schema_t *schema, const char *value, char *error_msg, size_t error_len) {
    if (schema == NULL) {
        if (error_msg != NULL && error_len > 0) {
            snprintf(error_msg, error_len, "NULL schema");
        }
        return false;
    }
    
    // Check if required field is empty
    if (schema->required && (value == NULL || is_empty_string(value))) {
        if (error_msg != NULL && error_len > 0) {
            snprintf(error_msg, error_len, "Required field is empty");
        }
        return false;
    }
    
    // If field is empty and not required, it's valid
    if (value == NULL || is_empty_string(value)) {
        return true;
    }
    
    // Validate based on type
    switch (schema->type) {
        case FIELD_TYPE_INT: {
            int dummy;
            if (!validate_int(value, &dummy)) {
                if (error_msg != NULL && error_len > 0) {
                    snprintf(error_msg, error_len, "Invalid integer: %s", value);
                }
                return false;
            }
            break;
        }
        
        case FIELD_TYPE_FLOAT: {
            double dummy;
            if (!validate_float(value, &dummy)) {
                if (error_msg != NULL && error_len > 0) {
                    snprintf(error_msg, error_len, "Invalid float: %s", value);
                }
                return false;
            }
            break;
        }
        
        case FIELD_TYPE_BOOL: {
            bool dummy;
            if (!validate_bool(value, &dummy)) {
                if (error_msg != NULL && error_len > 0) {
                    snprintf(error_msg, error_len, "Invalid boolean: %s", value);
                }
                return false;
            }
            break;
        }
        
        case FIELD_TYPE_STRING:
            // String validation: check length
            if (strlen(value) >= MAX_FIELD_LEN) {
                if (error_msg != NULL && error_len > 0) {
                    snprintf(error_msg, error_len, "String too long (max %d)", MAX_FIELD_LEN - 1);
                }
                return false;
            }
            break;
        
        default:
            // Unknown type - accept any value
            break;
    }
    
    return true;
}

void validate_record(record_t *record, const dataset_t *dataset) {
    if (record == NULL || dataset == NULL) {
        return;
    }
    
    record->is_valid = true;
    record->error_msg[0] = '\0';
    
    // Validate each field
    for (int i = 0; i < record->field_count && i < dataset->schema_count; i++) {
        field_t *field = &record->fields[i];
        const field_schema_t *schema = &dataset->schema[i];
        
        // Detect type if not set
        if (field->detected_type == FIELD_TYPE_UNKNOWN) {
            field->detected_type = detect_field_type(field->value);
        }
        
        // Validate field
        field->is_valid = validate_field(schema, field->value, 
                                        field->error_msg, sizeof(field->error_msg));
        
        if (!field->is_valid) {
            record->is_valid = false;
            if (strlen(record->error_msg) == 0) {
                snprintf(record->error_msg, sizeof(record->error_msg),
                        "Field '%s': %s", schema->name, field->error_msg);
            } else {
                char temp[256];
                snprintf(temp, sizeof(temp), "%s; Field '%s': %s",
                        record->error_msg, schema->name, field->error_msg);
                strncpy(record->error_msg, temp, sizeof(record->error_msg) - 1);
                record->error_msg[sizeof(record->error_msg) - 1] = '\0';
            }
        }
    }
    
    // Check for missing required fields
    for (int i = record->field_count; i < dataset->schema_count; i++) {
        if (dataset->schema[i].required) {
            record->is_valid = false;
            if (strlen(record->error_msg) == 0) {
                snprintf(record->error_msg, sizeof(record->error_msg),
                        "Missing required field: %s", dataset->schema[i].name);
            } else {
                char temp[256];
                snprintf(temp, sizeof(temp), "%s; Missing required field: %s",
                        record->error_msg, dataset->schema[i].name);
                strncpy(record->error_msg, temp, sizeof(record->error_msg) - 1);
                record->error_msg[sizeof(record->error_msg) - 1] = '\0';
            }
        }
    }
}
