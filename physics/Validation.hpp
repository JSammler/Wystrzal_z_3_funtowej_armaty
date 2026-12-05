#pragma once
#include <string>

#include "SimulationConfig.hpp"
#include "ProjectileState.hpp"
#include "Target.hpp"

struct ValidationResult
{
    bool statusOk = true;
    std::string errorMessage;

    explicit operator bool() const { return statusOk; }
};

ValidationResult Validation_Config(SimulationConfig& config);
ValidationResult Validation_NextStep(ProjectileState& state, SimulationConfig& config);
ValidationResult Validation_Target(Target& target);