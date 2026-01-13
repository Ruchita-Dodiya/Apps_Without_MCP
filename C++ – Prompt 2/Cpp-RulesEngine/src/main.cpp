#include "../include/decision_service.h"
#include "../include/rule.h"
#include "../include/exceptions.h"
#include <iostream>
#include <iomanip>
#include <map>

using namespace RulesEngine;

void printDecision(const Decision& decision) {
    std::cout << "\n=== Decision Result ===" << std::endl;
    std::cout << "Approved: " << (decision.approved ? "YES" : "NO") << std::endl;
    std::cout << "Reason: " << decision.reason << std::endl;
    
    if (!decision.matched_rules.empty()) {
        std::cout << "\nMatched Rules (" << decision.matched_rules.size() << "):" << std::endl;
        for (const auto& rule : decision.matched_rules) {
            std::cout << "  ✓ " << rule << std::endl;
        }
    }
    
    if (!decision.failed_rules.empty()) {
        std::cout << "\nFailed Rules (" << decision.failed_rules.size() << "):" << std::endl;
        for (const auto& rule : decision.failed_rules) {
            std::cout << "  ✗ " << rule << std::endl;
        }
    }
    std::cout << "======================\n" << std::endl;
}

void demonstrateLoanApproval() {
    std::cout << "\n=== Loan Approval Example ===" << std::endl;
    
    try {
        DecisionService service("config/loan_rules.txt");
        
        // Test case 1: Good applicant
        std::cout << "\nTest Case 1: Good Applicant" << std::endl;
        std::map<std::string, Value> applicant1 = {
            {"age", Value(35)},
            {"income", Value(75000)},
            {"credit_score", Value(750)},
            {"employment_status", Value("employed")},
            {"loan_amount", Value(50000)}
        };
        
        Decision decision1 = service.makeDecision(applicant1);
        printDecision(decision1);
        
        // Test case 2: Young applicant with low income
        std::cout << "\nTest Case 2: Young Applicant with Low Income" << std::endl;
        std::map<std::string, Value> applicant2 = {
            {"age", Value(20)},
            {"income", Value(20000)},
            {"credit_score", Value(650)},
            {"employment_status", Value("employed")},
            {"loan_amount", Value(30000)}
        };
        
        Decision decision2 = service.makeDecision(applicant2);
        printDecision(decision2);
        
        // Test case 3: High credit score but unemployed
        std::cout << "\nTest Case 3: High Credit Score but Unemployed" << std::endl;
        std::map<std::string, Value> applicant3 = {
            {"age", Value(40)},
            {"income", Value(0)},
            {"credit_score", Value(800)},
            {"employment_status", Value("unemployed")},
            {"loan_amount", Value(10000)}
        };
        
        Decision decision3 = service.makeDecision(applicant3);
        printDecision(decision3);
        
    } catch (const ConfigurationException& e) {
        std::cerr << "Configuration error: " << e.what() << std::endl;
        if (!e.getConfigFile().empty()) {
            std::cerr << "  Config file: " << e.getConfigFile() << std::endl;
        }
    } catch (const RulesException& e) {
        std::cerr << "Rules error: " << e.what() << std::endl;
    }
}

void demonstrateAccessControl() {
    std::cout << "\n=== Access Control Example ===" << std::endl;
    
    try {
        DecisionService service("config/access_rules.txt");
        
        // Test case 1: Admin user
        std::cout << "\nTest Case 1: Admin User" << std::endl;
        std::map<std::string, Value> user1 = {
            {"role", Value("admin")},
            {"department", Value("IT")},
            {"clearance_level", Value(5)},
            {"time_of_day", Value(14)} // 2 PM
        };
        
        Decision decision1 = service.makeDecision(user1);
        printDecision(decision1);
        
        // Test case 2: Regular user during business hours
        std::cout << "\nTest Case 2: Regular User During Business Hours" << std::endl;
        std::map<std::string, Value> user2 = {
            {"role", Value("user")},
            {"department", Value("Sales")},
            {"clearance_level", Value(2)},
            {"time_of_day", Value(10)} // 10 AM
        };
        
        Decision decision2 = service.makeDecision(user2);
        printDecision(decision2);
        
        // Test case 3: User outside business hours
        std::cout << "\nTest Case 3: User Outside Business Hours" << std::endl;
        std::map<std::string, Value> user3 = {
            {"role", Value("user")},
            {"department", Value("Sales")},
            {"clearance_level", Value(2)},
            {"time_of_day", Value(22)} // 10 PM
        };
        
        Decision decision3 = service.makeDecision(user3);
        printDecision(decision3);
        
    } catch (const ConfigurationException& e) {
        std::cerr << "Configuration error: " << e.what() << std::endl;
    } catch (const RulesException& e) {
        std::cerr << "Rules error: " << e.what() << std::endl;
    }
}

void demonstrateCustomRules() {
    std::cout << "\n=== Custom Rules Example ===" << std::endl;
    
    try {
        DecisionService service;
        
        // Create rules programmatically
        RulesEngine& engine = service.getEngine();
        
        // Rule 1: Age must be >= 18
        auto age_rule = std::make_shared<ComparisonRule>(
            "age_check",
            "age",
            Operator::GREATER_EQUAL,
            Value(18)
        );
        age_rule->setDescription("Applicant must be at least 18 years old");
        engine.addRule(age_rule);
        
        // Rule 2: Score must be > 70
        auto score_rule = std::make_shared<ComparisonRule>(
            "score_check",
            "score",
            Operator::GREATER_THAN,
            Value(70)
        );
        score_rule->setDescription("Score must be greater than 70");
        engine.addRule(score_rule);
        
        // Rule 3: Status must be "active"
        auto status_rule = std::make_shared<ComparisonRule>(
            "status_check",
            "status",
            Operator::EQUALS,
            Value("active")
        );
        status_rule->setDescription("Status must be active");
        engine.addRule(status_rule);
        
        // Combined rule: All must pass (AND)
        auto combined_rule = std::make_shared<LogicalRule>("all_checks", LogicalOperator::AND);
        combined_rule->addRule(age_rule);
        combined_rule->addRule(score_rule);
        combined_rule->addRule(status_rule);
        
        // Test cases
        std::cout << "\nTest Case 1: All conditions met" << std::endl;
        Context context1;
        context1.setValue("age", 25);
        context1.setValue("score", 85);
        context1.setValue("status", "active");
        Decision decision1 = service.makeDecision(context1);
        printDecision(decision1);
        
        std::cout << "\nTest Case 2: Score too low" << std::endl;
        Context context2;
        context2.setValue("age", 25);
        context2.setValue("score", 60);
        context2.setValue("status", "active");
        Decision decision2 = service.makeDecision(context2);
        printDecision(decision2);
        
    } catch (const RulesException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "C++ Rules Engine - Decision Service" << std::endl;
    std::cout << "========================================" << std::endl;
    
    demonstrateLoanApproval();
    demonstrateAccessControl();
    demonstrateCustomRules();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Demonstration Complete" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return 0;
}
