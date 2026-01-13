#include "data.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void dataset_init(dataset_t *dataset) {
    if (dataset == NULL) {
        return;
    }
    
    memset(dataset, 0, sizeof(dataset_t));
    dataset->valid_count = 0;
    dataset->invalid_count = 0;
}

int dataset_add_schema(dataset_t *dataset, const char *name, field_type_t type, bool required) {
    if (dataset == NULL || name == NULL) {
        return -1;
    }
    
    if (dataset->schema_count >= MAX_FIELDS) {
        log_error("dataset_add_schema: Maximum fields exceeded");
        return -1;
    }
    
    field_schema_t *schema = &dataset->schema[dataset->schema_count];
    strncpy(schema->name, name, MAX_FIELD_LEN - 1);
    schema->name[MAX_FIELD_LEN - 1] = '\0';
    schema->type = type;
    schema->required = required;
    dataset->schema_count++;
    
    return 0;
}

int dataset_add_record(dataset_t *dataset, record_t *record) {
    if (dataset == NULL || record == NULL) {
        return -1;
    }
    
    if (dataset->record_count >= MAX_RECORDS) {
        log_error("dataset_add_record: Maximum records exceeded");
        return -1;
    }
    
    dataset->records[dataset->record_count] = *record;
    dataset->record_count++;
    
    if (record->is_valid) {
        dataset->valid_count++;
    } else {
        dataset->invalid_count++;
    }
    
    return 0;
}

void dataset_print_stats(const dataset_t *dataset) {
    if (dataset == NULL) {
        return;
    }
    
    printf("\n=== Dataset Statistics ===\n");
    printf("Total Records: %d\n", dataset->record_count);
    printf("Valid Records: %d\n", dataset->valid_count);
    printf("Invalid Records: %d\n", dataset->invalid_count);
    printf("Schema Fields: %d\n", dataset->schema_count);
    
    if (dataset->schema_count > 0) {
        printf("\nSchema:\n");
        for (int i = 0; i < dataset->schema_count; i++) {
            const char *type_str = "UNKNOWN";
            switch (dataset->schema[i].type) {
                case FIELD_TYPE_STRING: type_str = "STRING"; break;
                case FIELD_TYPE_INT: type_str = "INT"; break;
                case FIELD_TYPE_FLOAT: type_str = "FLOAT"; break;
                case FIELD_TYPE_BOOL: type_str = "BOOL"; break;
                default: break;
            }
            printf("  %s: %s %s\n", 
                   dataset->schema[i].name, 
                   type_str,
                   dataset->schema[i].required ? "(required)" : "(optional)");
        }
    }
    printf("========================\n\n");
}

void dataset_print_records(const dataset_t *dataset, bool show_invalid) {
    if (dataset == NULL) {
        return;
    }
    
    printf("\n=== Records ===\n");
    for (int i = 0; i < dataset->record_count; i++) {
        const record_t *record = &dataset->records[i];
        
        if (!show_invalid && !record->is_valid) {
            continue;
        }
        
        printf("Record %d (Line %d): %s\n", 
               i + 1, record->line_number,
               record->is_valid ? "VALID" : "INVALID");
        
        if (!record->is_valid) {
            printf("  Error: %s\n", record->error_msg);
        }
        
        for (int j = 0; j < record->field_count && j < dataset->schema_count; j++) {
            const field_t *field = &record->fields[j];
            const field_schema_t *schema = &dataset->schema[j];
            
            printf("  %s: %s", schema->name, field->value);
            
            if (!field->is_valid) {
                printf(" [INVALID: %s]", field->error_msg);
            }
            printf("\n");
        }
        printf("\n");
    }
    printf("==============\n\n");
}

void dataset_cleanup(dataset_t *dataset) {
    // No dynamic memory to free in current implementation
    (void)dataset;
}
