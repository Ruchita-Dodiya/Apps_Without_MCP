# C++ Rules Engine - Decision Service

A C++ service that evaluates input against configurable rules and produces decisions. The system uses classes, configuration files, and a modular design for flexibility and maintainability.

## Features

- **Configurable Rules**: Load rules from configuration files
- **Multiple Rule Types**: Comparison, logical, and constant rules
- **Modular Design**: Separated into multiple header and source files
- **Type-Safe Values**: Supports string, integer, double, and boolean types
- **Decision Output**: Detailed decision results with matched/failed rules
- **Error Handling**: Comprehensive exception handling
- **Extensible**: Easy to add new rule types and operators

## Project Structure

```
Cpp-RulesEngine/
├── include/
│   ├── exceptions.h          # Custom exception classes
│   ├── value.h              # Value and Context classes
│   ├── rule.h               # Rule base classes and rule types
│   ├── rules_engine.h      # Rules engine for evaluation
│   ├── config_parser.h      # Configuration file parser
│   └── decision_service.h   # High-level decision service
├── src/
│   ├── value.cpp
│   ├── rule.cpp
│   ├── rules_engine.cpp
│   ├── config_parser.cpp
│   ├── decision_service.cpp
│   └── main.cpp             # Demonstration program
├── config/
│   ├── loan_rules.txt       # Example: Loan approval rules
│   └── access_rules.txt    # Example: Access control rules
├── Makefile
└── README.md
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
g++ -std=c++17 -Wall -Wextra -pedantic -g -Iinclude src/*.cpp -o rules_engine.exe
```

## Usage

Run the demonstration program:

```bash
./rules_engine
```

## Configuration File Format

Rules are defined in simple text files with the following format:

```
name:rule_name,type:comparison,field:field_name,operator:>=,target:100,description:Rule description
```

### Rule Types

1. **Comparison Rule**: Compares a field value with a target value
   - Required: `name`, `type`, `field`, `operator`, `target`
   - Optional: `description`

2. **Logical Rule**: Combines multiple rules with AND/OR/NOT
   - Required: `name`, `type`, `operator`
   - Optional: `description`

3. **Constant Rule**: Always returns true or false
   - Required: `name`, `type`
   - Optional: `value` (default: true), `description`

### Operators

**Comparison Operators:**
- `==` or `equals` - Equal to
- `!=` or `not_equals` - Not equal to
- `<` or `less_than` - Less than
- `<=` or `less_equal` - Less than or equal
- `>` or `greater_than` - Greater than
- `>=` or `greater_equal` - Greater than or equal
- `contains` - String contains
- `in` - Value in list
- `not_in` - Value not in list

**Logical Operators:**
- `and` - All rules must pass
- `or` - At least one rule must pass
- `not` - Negate the rule result

### Example Configuration

```txt
# Loan approval rules
name:age_check,type:comparison,field:age,operator:>=,target:21,description:Must be 21 or older
name:income_check,type:comparison,field:income,operator:>=,target:30000,description:Income must be at least $30k
name:credit_check,type:comparison,field:credit_score,operator:>=,target:650,description:Credit score must be 650+
```

## API Examples

### Using the Decision Service

```cpp
#include "decision_service.h"
using namespace RulesEngine;

// Load configuration and create service
DecisionService service("config/rules.txt");

// Prepare input data
std::map<std::string, Value> input = {
    {"age", Value(25)},
    {"income", Value(50000)},
    {"credit_score", Value(700)}
};

// Make decision
Decision decision = service.makeDecision(input);

// Check result
if (decision.approved) {
    std::cout << "Approved!" << std::endl;
} else {
    std::cout << "Rejected: " << decision.reason << std::endl;
}
```

### Creating Rules Programmatically

```cpp
#include "rule.h"
using namespace RulesEngine;

// Create comparison rule
auto rule = std::make_shared<ComparisonRule>(
    "age_check",
    "age",
    Operator::GREATER_EQUAL,
    Value(18)
);

// Add to engine
RulesEngine engine;
engine.addRule(rule);

// Evaluate
Context context;
context.setValue("age", 25);
bool result = rule->evaluate(context);
```

### Using Logical Rules

```cpp
// Create logical AND rule
auto and_rule = std::make_shared<LogicalRule>("combined", LogicalOperator::AND);
and_rule->addRule(rule1);
and_rule->addRule(rule2);
and_rule->addRule(rule3);

// All rules must pass
bool result = and_rule->evaluate(context);
```

## Decision Output

The `Decision` structure contains:

- `approved`: Boolean indicating if all rules passed
- `reason`: Human-readable explanation
- `matched_rules`: List of rules that passed
- `failed_rules`: List of rules that failed

## Value Types

The `Value` class supports:
- **String**: Text values
- **Integer**: Whole numbers
- **Double**: Floating-point numbers
- **Boolean**: True/false values
- **Null**: Missing/undefined values

Automatic type conversion is performed when comparing values of different types.

## Error Handling

The system uses a custom exception hierarchy:

- `RulesException`: Base exception
- `ConfigurationException`: Configuration file errors
- `RuleEvaluationException`: Rule evaluation errors
- `InvalidInputException`: Invalid input data errors

## Example Use Cases

1. **Loan Approval**: Evaluate loan applications based on age, income, credit score
2. **Access Control**: Control system access based on role, time, clearance level
3. **Content Filtering**: Filter content based on age, category, rating
4. **Workflow Decisions**: Make decisions in business workflows
5. **Validation**: Validate data against business rules

## Requirements

- C++17 or later
- GCC or compatible compiler
- Make (optional, for using Makefile)

## Design Patterns Used

1. **Strategy Pattern**: Different rule types with common interface
2. **Factory Pattern**: RuleFactory for creating rules from configuration
3. **Service Pattern**: DecisionService provides high-level interface
4. **RAII**: Automatic resource management

## Extending the System

### Adding New Rule Types

1. Create a new class inheriting from `Rule`
2. Implement the `evaluate()` method
3. Add factory support in `RuleFactory`
4. Update configuration parser if needed

### Adding New Operators

1. Add operator to `Operator` enum
2. Implement comparison logic in `ComparisonRule::compare()`
3. Update configuration parser to recognize new operator

## Example Output

```
========================================
C++ Rules Engine - Decision Service
========================================

=== Loan Approval Example ===

Test Case 1: Good Applicant

=== Decision Result ===
Approved: YES
Reason: Rule 'age_check' passed: Applicant must be at least 21 years old; Rule 'income_check' passed: Annual income must be at least $30,000; Rule 'credit_score_check' passed: Credit score must be at least 650; Rule 'employment_check' passed: Must be currently employed; Rule 'loan_amount_check' passed: Loan amount cannot exceed $100,000

Matched Rules (5):
  ✓ age_check
  ✓ income_check
  ✓ credit_score_check
  ✓ employment_check
  ✓ loan_amount_check
======================
```

## Cleanup

To remove build artifacts:

```bash
make clean
```

## Notes

- All rules must pass for a decision to be approved (AND logic by default)
- Rules are evaluated in the order they were added
- Configuration files support comments (lines starting with # or ;)
- The system is thread-safe for read operations but not for concurrent modifications
