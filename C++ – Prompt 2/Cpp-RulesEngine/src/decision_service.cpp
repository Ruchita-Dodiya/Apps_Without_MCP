#include "../include/decision_service.h"
#include "../include/exceptions.h"

namespace RulesEngine {

DecisionService::DecisionService() {}

DecisionService::DecisionService(const std::string& config_file) 
    : config_file_(config_file) {
    loadConfiguration(config_file);
}

void DecisionService::loadConfiguration(const std::string& config_file) {
    config_file_ = config_file;
    engine_.clear();
    parser_.loadFromFile(config_file, engine_);
}

void DecisionService::loadConfigurationFromString(const std::string& config) {
    config_file_.clear();
    engine_.clear();
    parser_.loadFromString(config, engine_);
}

Decision DecisionService::makeDecision(const std::map<std::string, Value>& input_data) const {
    Context context;
    for (const auto& pair : input_data) {
        context.setValue(pair.first, pair.second);
    }
    return makeDecision(context);
}

Decision DecisionService::makeDecision(const Context& context) const {
    return engine_.evaluate(context);
}

void DecisionService::reload() {
    if (!config_file_.empty()) {
        loadConfiguration(config_file_);
    }
}

} // namespace RulesEngine
