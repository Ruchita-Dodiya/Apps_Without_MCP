#include "../include/value.h"
#include "../include/exceptions.h"
#include <sstream>
#include <cctype>
#include <algorithm>

namespace RulesEngine {

Value::Value() : type_(ValueType::NULL_VALUE) {}

Value::Value(const std::string& val) : type_(ValueType::STRING), data_(val) {}

Value::Value(int val) : type_(ValueType::INTEGER), data_(val) {}

Value::Value(double val) : type_(ValueType::DOUBLE), data_(val) {}

Value::Value(bool val) : type_(ValueType::BOOLEAN), data_(val) {}

std::string Value::asString() const {
    switch (type_) {
        case ValueType::STRING:
            return std::get<std::string>(data_);
        case ValueType::INTEGER:
            return std::to_string(std::get<int>(data_));
        case ValueType::DOUBLE:
            return std::to_string(std::get<double>(data_));
        case ValueType::BOOLEAN:
            return std::get<bool>(data_) ? "true" : "false";
        case ValueType::NULL_VALUE:
            return "null";
    }
    return "";
}

int Value::asInteger() const {
    switch (type_) {
        case ValueType::INTEGER:
            return std::get<int>(data_);
        case ValueType::DOUBLE:
            return static_cast<int>(std::get<double>(data_));
        case ValueType::BOOLEAN:
            return std::get<bool>(data_) ? 1 : 0;
        case ValueType::STRING: {
            try {
                return std::stoi(std::get<std::string>(data_));
            } catch (...) {
                throw InvalidInputException("Cannot convert string to integer: " + std::get<std::string>(data_));
            }
        }
        case ValueType::NULL_VALUE:
            return 0;
    }
    return 0;
}

double Value::asDouble() const {
    switch (type_) {
        case ValueType::DOUBLE:
            return std::get<double>(data_);
        case ValueType::INTEGER:
            return static_cast<double>(std::get<int>(data_));
        case ValueType::BOOLEAN:
            return std::get<bool>(data_) ? 1.0 : 0.0;
        case ValueType::STRING: {
            try {
                return std::stod(std::get<std::string>(data_));
            } catch (...) {
                throw InvalidInputException("Cannot convert string to double: " + std::get<std::string>(data_));
            }
        }
        case ValueType::NULL_VALUE:
            return 0.0;
    }
    return 0.0;
}

bool Value::asBoolean() const {
    switch (type_) {
        case ValueType::BOOLEAN:
            return std::get<bool>(data_);
        case ValueType::INTEGER:
            return std::get<int>(data_) != 0;
        case ValueType::DOUBLE:
            return std::get<double>(data_) != 0.0;
        case ValueType::STRING: {
            std::string str = std::get<std::string>(data_);
            std::transform(str.begin(), str.end(), str.begin(), ::tolower);
            return str == "true" || str == "1" || str == "yes";
        }
        case ValueType::NULL_VALUE:
            return false;
    }
    return false;
}

bool Value::operator==(const Value& other) const {
    if (type_ != other.type_) {
        // Try type conversion for comparison
        if (type_ == ValueType::INTEGER && other.type_ == ValueType::DOUBLE) {
            return asDouble() == other.asDouble();
        }
        if (type_ == ValueType::DOUBLE && other.type_ == ValueType::INTEGER) {
            return asDouble() == other.asDouble();
        }
        return false;
    }
    
    switch (type_) {
        case ValueType::STRING:
            return std::get<std::string>(data_) == std::get<std::string>(other.data_);
        case ValueType::INTEGER:
            return std::get<int>(data_) == std::get<int>(other.data_);
        case ValueType::DOUBLE:
            return std::get<double>(data_) == std::get<double>(other.data_);
        case ValueType::BOOLEAN:
            return std::get<bool>(data_) == std::get<bool>(other.data_);
        case ValueType::NULL_VALUE:
            return true;
    }
    return false;
}

bool Value::operator!=(const Value& other) const {
    return !(*this == other);
}

bool Value::operator<(const Value& other) const {
    if (type_ == ValueType::INTEGER && other.type_ == ValueType::INTEGER) {
        return std::get<int>(data_) < std::get<int>(other.data_);
    }
    return asDouble() < other.asDouble();
}

bool Value::operator<=(const Value& other) const {
    return *this < other || *this == other;
}

bool Value::operator>(const Value& other) const {
    return !(*this <= other);
}

bool Value::operator>=(const Value& other) const {
    return !(*this < other);
}

std::string Value::toString() const {
    return asString();
}

Value Value::fromString(const std::string& str) {
    Value val;
    val.setTypeFromString(str);
    return val;
}

void Value::setTypeFromString(const std::string& str) {
    if (str.empty()) {
        type_ = ValueType::NULL_VALUE;
        return;
    }
    
    // Check for boolean
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if (lower == "true" || lower == "false" || lower == "yes" || lower == "no") {
        type_ = ValueType::BOOLEAN;
        data_ = (lower == "true" || lower == "yes");
        return;
    }
    
    // Check for null
    if (lower == "null" || lower == "none") {
        type_ = ValueType::NULL_VALUE;
        return;
    }
    
    // Try integer
    try {
        size_t pos;
        int int_val = std::stoi(str, &pos);
        if (pos == str.length()) {
            type_ = ValueType::INTEGER;
            data_ = int_val;
            return;
        }
    } catch (...) {
        // Not an integer
    }
    
    // Try double
    try {
        size_t pos;
        double double_val = std::stod(str, &pos);
        if (pos == str.length()) {
            type_ = ValueType::DOUBLE;
            data_ = double_val;
            return;
        }
    } catch (...) {
        // Not a double
    }
    
    // Default to string
    type_ = ValueType::STRING;
    data_ = str;
}

// Context implementation
void Context::setValue(const std::string& key, const Value& value) {
    values_[key] = value;
}

void Context::setValue(const std::string& key, const std::string& value) {
    values_[key] = Value(value);
}

void Context::setValue(const std::string& key, int value) {
    values_[key] = Value(value);
}

void Context::setValue(const std::string& key, double value) {
    values_[key] = Value(value);
}

void Context::setValue(const std::string& key, bool value) {
    values_[key] = Value(value);
}

Value Context::getValue(const std::string& key) const {
    auto it = values_.find(key);
    if (it != values_.end()) {
        return it->second;
    }
    return Value(); // Returns null value
}

bool Context::hasValue(const std::string& key) const {
    return values_.find(key) != values_.end();
}

std::vector<std::string> Context::getKeys() const {
    std::vector<std::string> keys;
    keys.reserve(values_.size());
    for (const auto& pair : values_) {
        keys.push_back(pair.first);
    }
    return keys;
}

void Context::clear() {
    values_.clear();
}

} // namespace RulesEngine
