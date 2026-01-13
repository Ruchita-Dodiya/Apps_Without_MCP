#ifndef VALIDATOR_H
#define VALIDATOR_H

#include "data.h"

/**
 * Detect field type from string value
 */
field_type_t detect_field_type(const char *value);

/**
 * Validate field value against schema
 */
bool validate_field(const field_schema_t *schema, const char *value, char *error_msg, size_t error_len);

/**
 * Validate integer value
 */
bool validate_int(const char *value, int *result);

/**
 * Validate float value
 */
bool validate_float(const char *value, double *result);

/**
 * Validate boolean value
 */
bool validate_bool(const char *value, bool *result);

/**
 * Validate email format (simple check)
 */
bool validate_email(const char *value);

/**
 * Validate record against schema
 */
void validate_record(record_t *record, const dataset_t *dataset);

#endif /* VALIDATOR_H */
