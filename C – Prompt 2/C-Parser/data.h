#ifndef DATA_H
#define DATA_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_FIELD_LEN 256
#define MAX_RECORDS 1000
#define MAX_FIELDS 32

typedef enum {
    FIELD_TYPE_STRING,
    FIELD_TYPE_INT,
    FIELD_TYPE_FLOAT,
    FIELD_TYPE_BOOL,
    FIELD_TYPE_UNKNOWN
} field_type_t;

typedef struct {
    char name[MAX_FIELD_LEN];
    field_type_t type;
    bool required;
} field_schema_t;

typedef struct {
    char value[MAX_FIELD_LEN];
    field_type_t detected_type;
    bool is_valid;
    char error_msg[128];
} field_t;

typedef struct {
    field_t fields[MAX_FIELDS];
    int field_count;
    int line_number;
    bool is_valid;
    char error_msg[256];
} record_t;

typedef struct {
    record_t records[MAX_RECORDS];
    int record_count;
    field_schema_t schema[MAX_FIELDS];
    int schema_count;
    int valid_count;
    int invalid_count;
} dataset_t;

/**
 * Initialize a dataset
 */
void dataset_init(dataset_t *dataset);

/**
 * Add a field schema to dataset
 */
int dataset_add_schema(dataset_t *dataset, const char *name, field_type_t type, bool required);

/**
 * Add a record to dataset
 */
int dataset_add_record(dataset_t *dataset, record_t *record);

/**
 * Print dataset statistics
 */
void dataset_print_stats(const dataset_t *dataset);

/**
 * Print all records
 */
void dataset_print_records(const dataset_t *dataset, bool show_invalid);

/**
 * Free dataset resources
 */
void dataset_cleanup(dataset_t *dataset);

#endif /* DATA_H */
