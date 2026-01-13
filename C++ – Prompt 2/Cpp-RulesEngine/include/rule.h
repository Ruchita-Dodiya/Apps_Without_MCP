#ifndef RULE_H
#define RULE_H

#include "value.h"
#include <string>
#include <vector>
#include <memory>

namespace RulesEngine {

/**
 * Comparison operators for rules
 */
enum class Operator {
    EQUALS,           // ==
    NOT_EQUALS,       // !=
    LESS_THAN,        // <
    LESS_EQUAL,       // <=
    GREATER_THAN,     // >
    GREATER_EQUAL,    // >=
    CONTAINS,         // string contains
    IN,               // value in list
    NOT_IN            // value not in list
};

/**
 * Logical operators for combining rules
 */
enum class LogicalOperator {
    AND,
    OR,
    NOT
};

/**
 * Base abstract class for all rules
 */
class Rule {
public:
    explicit Rule(const std::string& name);
    virtual ~Rule() = default;
    
    // Non-copyable, movable
    Rule(const Rule&) = delete;
    Rule& operator=(const Rule&) = delete;
    Rule(Rule&&) noexcept = default;
    Rule& operator=(Rule&&) noexcept = default;
    
    /**
     * Evaluate rule against context
     */
    virtual bool evaluate(const Context& context) const = 0;
    
    /**
     * Get rule name
     */
    const std::string& getName() const { return name_; }
    
    /**
     * Get rule description
     */
    const std::string& getDescription() const { return description_; }
    
    /**
     * Set rule description
     */
    void setDescription(const std::string& desc) { description_ = desc; }
    
protected:
    std::string name_;
    std::string description_;
};

/**
 * Comparison rule - compares a field value with a target value
 */
class ComparisonRule : public Rule {
public:
    ComparisonRule(const std::string& name, 
                   const std::string& field,
                   Operator op,
                   const Value& target);
    
    bool evaluate(const Context& context) const override;
    
    const std::string& getField() const { return field_; }
    Operator getOperator() const { return operator_; }
    const Value& getTarget() const { return target_; }
    
private:
    std::string field_;
    Operator operator_;
    Value target_;
    
    bool compare(const Value& left, const Value& right, Operator op) const;
};

/**
 * Logical rule - combines multiple rules with logical operators
 */
class LogicalRule : public Rule {
public:
    LogicalRule(const std::string& name, LogicalOperator op);
    
    void addRule(std::shared_ptr<Rule> rule);
    void setRules(const std::vector<std::shared_ptr<Rule>>& rules);
    
    bool evaluate(const Context& context) const override;
    
    LogicalOperator getLogicalOperator() const { return logical_operator_; }
    const std::vector<std::shared_ptr<Rule>>& getRules() const { return rules_; }
    
private:
    LogicalOperator logical_operator_;
    std::vector<std::shared_ptr<Rule>> rules_;
};

/**
 * Always true/false rule
 */
class ConstantRule : public Rule {
public:
    ConstantRule(const std::string& name, bool value);
    
    bool evaluate(const Context& context) const override;
    
private:
    bool value_;
};

/**
 * Rule factory - creates rules from configuration
 */
class RuleFactory {
public:
    static std::shared_ptr<Rule> createRule(const std::string& type,
                                            const std::string& name,
                                            const std::map<std::string, Value>& config);
};

} // namespace RulesEngine

#endif /* RULE_H */
