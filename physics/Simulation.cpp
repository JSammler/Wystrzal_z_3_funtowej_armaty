#include <stdexcept>
#include <iostream>

#include "Simulation.hpp"
#include "PhysicsCalculations.hpp"
#include "ProjectileState.hpp"
#include "SimulationConfig.hpp"
#include "Validation.hpp"
#include "SaveResults.hpp"

void Simulation::AddStep(const ProjectileState& state_)
{
    auto newStack = new StepsStack{state_};

    tail->next = newStack;
    tail = newStack;
    count++;
}

Simulation::Simulation(Target target_)
{
    if (auto validation_target = Validation_Target(target_); !validation_target) throw std::runtime_error(validation_target.errorMessage);

    target = target_;
    config = SimulationConfig();
    stack.state = initialState(config);
}
Simulation::Simulation(Target target_, SimulationConfig config_)
{
    if (auto validation_target = Validation_Target(target_); !validation_target) throw std::runtime_error(validation_target.errorMessage);
    if (auto validation_config = Validation_Config(config_); !validation_config) throw std::runtime_error(validation_config.errorMessage);

    target = target_;
    config = config_;
    stack.state = initialState(config);
}
Simulation::~Simulation()
{
    auto current = stack.next;
    while (current)
    {
        auto next = current->next;
        delete current;
        current = next;
    }
}

ValidationResult Simulation::Run()
{
    if (SimulationFinished) throw std::runtime_error("Simulation has already been run");

    ProjectileState currentStep = stack.state;
    ProjectileState nextStep;
    SimulationFinished = true;

    while (currentStep.time < config.maxTime_s)
    {
        nextStep = eulerStep(config, currentStep);
        // w systemie dwójkowym 0.001 nie da się zapisać wymiernie więc count mnożymy przez krok aby zachować doładność
        nextStep.time = static_cast<double>(count) * config.timeStep_s;
        AddStep(nextStep);

        if (auto collision = target.SphereCollision(currentStep, nextStep); collision)
        {
            tail->state = interpolateState(currentStep, nextStep, collision.f);

            auto fileName = getFileName();
            if (auto result = SaveBin(&stack, count, fileName); !result) { std::cerr << result.errorMessage << std::endl; }
            if (auto result = SaveCsv(&stack, fileName); !result) { std::cerr << result.errorMessage << std::endl; }

            return {true, "Projectile hit the target"};
        }

        if (auto validation_result = Validation_NextStep(nextStep, config); !validation_result)
        {
            tail->state = lastStepCorrection(currentStep, nextStep);

            auto fileName = getFileName();
            if (auto result = SaveBin(&stack, count, fileName); !result) { std::cerr << result.errorMessage << std::endl; }
            if (auto result = SaveCsv(&stack, fileName); !result) { std::cerr << result.errorMessage << std::endl; }

            return {true, validation_result.errorMessage};
        }
        currentStep = nextStep;
    }
    return {false, "Projectile exceeded maximum time in air"};
}

StepsStack Simulation::getResult() const
{
    if (!SimulationFinished) throw std::runtime_error("Simulation has not yet been ran");
    return stack;
}

int Simulation::getCount() const
{
    if (!SimulationFinished) throw std::runtime_error("Simulation has not yet been ran");
    return count;
}
