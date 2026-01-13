#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

namespace RulesEngine {

/**
 * Base exception class for rules engine errors
 */
class RulesException : public std::exception {
public:
    explicit RulesException(const std::string& message) 
        : message_(message) {}
    
    virtual ~RulesException() noexcept = default;
    
    const char* what() const noexcept override {
        return message_.c_str();
    }
    
protected:
    std::string message_;
};

/**
 * Exception for configuration errors
 */
class ConfigurationException : public RulesException {
public:
    explicit ConfigurationException(const std::string& message, const std::string& config_file = "")
        : RulesException(message), config_file_(config_file) {}
    
    const std::string& getConfigFile() const { return config_file_; }
    
private:
    std::string config_file_;
};

/**
 * Exception for rule evaluation errors
 */
class RuleEvaluationException : public RulesException {
public:
    explicit RuleEvaluationException(const std::string& message, const std::string& rule_name = "")
        : RulesException(message), rule_name_(rule_name) {}
    
    const std::string& getRuleName() const { return rule_name_; }
    
private:
    std::string rule_name_;
};

/**
 * Exception for invalid input data
 */
class InvalidInputException : public RulesException {
public:
    explicit InvalidInputException(const std::string& message)
        : RulesException(message) {}
};

} // namespace RulesEngine

#endif /* EXCEPTIONS_H */
