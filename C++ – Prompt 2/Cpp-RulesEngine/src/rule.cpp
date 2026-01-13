#include "../include/rule.h"
#include "../include/exceptions.h"
#include <algorithm>
#include <sstream>

namespace RulesEngine {

Rule::Rule(const std::string& name) : name_(name) {}

// ComparisonRule implementation
ComparisonRule::ComparisonRule(const std::string& name,
                               const std::string& field,
                               Operator op,
                               const Value& target)
    : Rule(name), field_(field), operator_(op), target_(target) {}

bool ComparisonRule::evaluate(const Context& context) const {
    if (!context.hasValue(field_)) {
        return false; // Field not found
    }
    
    Value field_value = context.getValue(field_);
    return compare(field_value, target_, operator_);
}

bool ComparisonRule::compare(const Value& left, const Value& right, Operator op) const {
    switch (op) {
        case Operator::EQUALS:
            return left == right;
        case Operator::NOT_EQUALS:
            return left != right;
        case Operator::LESS_THAN:
            return left < right;
        case Operator::LESS_EQUAL:
            return left <= right;
        case Operator::GREATER_THAN:
            return left > right;
        case Operator::GREATER_EQUAL:
            return left >= right;
        case Operator::CONTAINS: {
            if (!left.isString() || !right.isString()) {
                return false;
            }
            std::string left_str = left.asString();
            std::string right_str = right.asString();
            return left_str.find(right_str) != std::string::npos;
        }
        case Operator::IN:
        case Operator::NOT_IN:
            // These require special handling with lists
            // For now, treat as equals/not equals
            return (op == Operator::IN) ? (left == right) : (left != right);
        default:
            return false;
    }
}

// LogicalRule implementation
LogicalRule::LogicalRule(const std::string& name, LogicalOperator op)
    : Rule(name), logical_operator_(op) {}

void LogicalRule::addRule(std::shared_ptr<Rule> rule) {
    if (rule) {
        rules_.push_back(rule);
    }
}

void LogicalRule::setRules(const std::vector<std::shared_ptr<Rule>>& rules) {
    rules_ = rules;
}

bool LogicalRule::evaluate(const Context& context) const {
    if (rules_.empty()) {
        return false;
    }
    
    switch (logical_operator_) {
        case LogicalOperator::AND: {
            for (const auto& rule : rules_) {
                if (!rule->evaluate(context)) {
                    return false;
                }
            }
            return true;
        }
        case LogicalOperator::OR: {
            for (const auto& rule : rules_) {
                if (rule->evaluate(context)) {
                    return true;
                }
            }
            return false;
        }
        case LogicalOperator::NOT: {
            if (rules_.size() != 1) {
                throw RuleEvaluationException("NOT operator requires exactly one rule", name_);
            }
            return !rules_[0]->evaluate(context);
        }
        default:
            return false;
    }
}

// ConstantRule implementation
ConstantRule::ConstantRule(const std::string& name, bool value)
    : Rule(name), value_(value) {}

bool ConstantRule::evaluate(const Context& context) const {
    (void)context; // Unused
    return value_;
}

// RuleFactory implementation
std::shared_ptr<Rule> RuleFactory::createRule(const std::string& type,
                                              const std::string& name,
                                              const std::map<std::string, Value>& config) {
    if (type == "comparison") {
        if (config.find("field") == config.end() || 
            config.find("operator") == config.end() ||
            config.find("target") == config.end()) {
            throw ConfigurationException("Comparison rule requires 'field', 'operator', and 'target'");
        }
        
        std::string field = config.at("field").asString();
        std::string op_str = config.at("operator").asString();
        Value target = config.at("target");
        
        Operator op = Operator::EQUALS;
        if (op_str == "==" || op_str == "equals") op = Operator::EQUALS;
        else if (op_str == "!=" || op_str == "not_equals") op = Operator::NOT_EQUALS;
        else if (op_str == "<" || op_str == "less_than") op = Operator::LESS_THAN;
        else if (op_str == "<=" || op_str == "less_equal") op = Operator::LESS_EQUAL;
        else if (op_str == ">" || op_str == "greater_than") op = Operator::GREATER_THAN;
        else if (op_str == ">=" || op_str == "greater_equal") op = Operator::GREATER_EQUAL;
        else if (op_str == "contains") op = Operator::CONTAINS;
        else if (op_str == "in") op = Operator::IN;
        else if (op_str == "not_in") op = Operator::NOT_IN;
        
        auto rule = std::make_shared<ComparisonRule>(name, field, op, target);
        if (config.find("description") != config.end()) {
            rule->setDescription(config.at("description").asString());
        }
        return rule;
    }
    else if (type == "logical") {
        if (config.find("operator") == config.end()) {
            throw ConfigurationException("Logical rule requires 'operator'");
        }
        
        std::string op_str = config.at("operator").asString();
        LogicalOperator op = LogicalOperator::AND;
        if (op_str == "and") op = LogicalOperator::AND;
        else if (op_str == "or") op = LogicalOperator::OR;
        else if (op_str == "not") op = LogicalOperator::NOT;
        
        auto rule = std::make_shared<LogicalRule>(name, op);
        if (config.find("description") != config.end()) {
            rule->setDescription(config.at("description").asString());
        }
        return rule;
    }
    else if (type == "constant") {
        bool value = true;
        if (config.find("value") != config.end()) {
            value = config.at("value").asBoolean();
        }
        auto rule = std::make_shared<ConstantRule>(name, value);
        if (config.find("description") != config.end()) {
            rule->setDescription(config.at("description").asString());
        }
        return rule;
    }
    
    throw ConfigurationException("Unknown rule type: " + type);
}

} // namespace RulesEngine
