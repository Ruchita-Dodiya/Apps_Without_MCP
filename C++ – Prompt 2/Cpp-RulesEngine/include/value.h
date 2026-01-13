#ifndef VALUE_H
#define VALUE_H

#include <string>
#include <variant>
#include <map>
#include <vector>
#include <memory>

namespace RulesEngine {

/**
 * Value types supported by the rules engine
 */
enum class ValueType {
    STRING,
    INTEGER,
    DOUBLE,
    BOOLEAN,
    NULL_VALUE
};

/**
 * Value class to hold different data types
 * Used for input data and rule comparisons
 */
class Value {
public:
    // Constructors
    Value();
    explicit Value(const std::string& val);
    explicit Value(int val);
    explicit Value(double val);
    explicit Value(bool val);
    
    // Copy and move constructors
    Value(const Value& other) = default;
    Value(Value&& other) noexcept = default;
    Value& operator=(const Value& other) = default;
    Value& operator=(Value&& other) noexcept = default;
    
    // Type checking
    ValueType getType() const { return type_; }
    bool isString() const { return type_ == ValueType::STRING; }
    bool isInteger() const { return type_ == ValueType::INTEGER; }
    bool isDouble() const { return type_ == ValueType::DOUBLE; }
    bool isBoolean() const { return type_ == ValueType::BOOLEAN; }
    bool isNull() const { return type_ == ValueType::NULL_VALUE; }
    
    // Value getters
    std::string asString() const;
    int asInteger() const;
    double asDouble() const;
    bool asBoolean() const;
    
    // Comparison operators
    bool operator==(const Value& other) const;
    bool operator!=(const Value& other) const;
    bool operator<(const Value& other) const;
    bool operator<=(const Value& other) const;
    bool operator>(const Value& other) const;
    bool operator>=(const Value& other) const;
    
    // Convert to string representation
    std::string toString() const;
    
    // Create from string (auto-detect type)
    static Value fromString(const std::string& str);
    
private:
    ValueType type_;
    std::variant<std::string, int, double, bool> data_;
    
    void setTypeFromString(const std::string& str);
};

/**
 * Context for rule evaluation - holds input data
 */
class Context {
public:
    Context() = default;
    
    // Set value
    void setValue(const std::string& key, const Value& value);
    void setValue(const std::string& key, const std::string& value);
    void setValue(const std::string& key, int value);
    void setValue(const std::string& key, double value);
    void setValue(const std::string& key, bool value);
    
    // Get value
    Value getValue(const std::string& key) const;
    bool hasValue(const std::string& key) const;
    
    // Get all keys
    std::vector<std::string> getKeys() const;
    
    // Clear context
    void clear();
    
private:
    std::map<std::string, Value> values_;
};

} // namespace RulesEngine

#endif /* VALUE_H */
