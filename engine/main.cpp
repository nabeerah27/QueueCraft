#include <iostream>
#include <memory>
#include <limits>
#include <string>
#include "TimeUnit.h"
#include "mm1.h"
#include "mmc.h"
#include "mg1.h"
#include "mgc.h"
#include "gg1.h"
#include "ggc.h"

// Helper function to safely read integer options from user
int getMenuChoice(int minOption, int maxOption) {
    int choice;
    while (true) 
    {
        std::cout << "Enter choice (" << minOption << "-" << maxOption << "): ";
        if (std::cin >> choice && choice >= minOption && choice <= maxOption) 
        {
            return choice;
        }
        std::cout << "Invalid input. Please try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Helper function to prompt for rate/mean input details
double promptRateOrMeanInput(const std::string& inputName, InputType& type, TimeUnit& unit) {
    
    double value;
    std::cout << "\n----------------------------------------\n";
    std::cout << " Configure " << inputName << " Parameters\n";
    std::cout << "----------------------------------------\n";
    
    std::cout << "Input Type for " << inputName << ":\n";
    std::cout << "  1. Rate (Customers per unit time)\n";
    std::cout << "  2. Mean Duration (Time per customer)\n";
    type = (getMenuChoice(1, 2) == 1) ? InputType::RATE : InputType::MEAN;

    std::cout << "\nEnter Value: ";
    while (!(std::cin >> value) || value <= 0) 
    {
        std::cout << "Please enter a positive numeric value: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "\nTime Unit for " << inputName << ":\n";
    std::cout << "  1. Seconds\n";
    std::cout << "  2. Minutes\n";
    std::cout << "  3. Hours\n";

    int uChoice = getMenuChoice(1, 3);

    if (uChoice == 1) unit = TimeUnit::SECONDS;
    else if (uChoice == 2) unit = TimeUnit::MINUTES;
    else unit = TimeUnit::HOURS;

    return value;
}

// Helper function to prompt for desired output time unit
TimeUnit promptOutputTimeUnit() {
    std::cout << "\n----------------------------------------\n";
    std::cout << " Select Output Time Unit for W and Wq\n";
    std::cout << "----------------------------------------\n";
    std::cout << "  1. Seconds\n";
    std::cout << "  2. Minutes\n";
    std::cout << "  3. Hours\n";
    int choice = getMenuChoice(1, 3);
    if (choice == 1) return TimeUnit::SECONDS;
    if (choice == 2) return TimeUnit::MINUTES;
    return TimeUnit::HOURS;
}

std::string getUnitString(TimeUnit unit) {
    switch (unit) 
    {
        case TimeUnit::SECONDS: return "seconds";
        case TimeUnit::MINUTES: return "minutes";
        case TimeUnit::HOURS:   return "hours";
    }
    return "minutes";
}

int main() {

    std::cout << "========================================\n";
    std::cout << "       QUEUE MODEL CALCULATOR           \n";
    std::cout << "========================================\n";
    std::cout << "Select Model Distribution:\n";
    std::cout << "  1. M/M/1 (Poisson Arrival, Exponential Service, 1 Server)\n";
    std::cout << "  2. M/M/c (Poisson Arrival, Exponential Service, Multi-Server)\n";
    std::cout << "  3. M/G/1 (Poisson Arrival, General Service, 1 Server)\n";
    std::cout << "  4. M/G/c (Poisson Arrival, General Service, Multi-Server)\n";
    std::cout << "  5. G/G/1 (General Arrival, General Service, 1 Server)\n";
    std::cout << "  6. G/G/c (General Arrival, General Service, Multi-Server)\n";
    
    int modelChoice = getMenuChoice(1, 6);

    // Prompt Arrival Parameters
    InputType arrType;
    TimeUnit arrUnit;
    double arrValue = promptRateOrMeanInput("Arrival", arrType, arrUnit);

    // Prompt Service Parameters
    InputType servType;
    TimeUnit servUnit;
    double servValue = promptRateOrMeanInput("Service", servType, servUnit);

    // Convert to baseline rates (customers / minute)
    double lambda = TimeConverter::toStandardRate(arrValue, arrType, arrUnit);
    double mu = TimeConverter::toStandardRate(servValue, servType, servUnit);

    // Prompt Output Time Unit
    TimeUnit outUnit = promptOutputTimeUnit();

    // Construct selected model dynamically
    std::unique_ptr<QueueModel> model = nullptr;
    std::string modelName = "";

    try 
    {
        if (modelChoice == 1) { // M/M/1
            modelName = "M/M/1";
            model = std::make_unique<MM1>(lambda, mu);
        } 
        else if (modelChoice == 2) { // M/M/c
            modelName = "M/M/c";
            std::cout << "\nEnter number of servers (c): ";
            int c = getMenuChoice(1, 100);
            model = std::make_unique<MMC>(lambda, mu, c);
        } 
        else if (modelChoice == 3) { // M/G/1
            modelName = "M/G/1";
            std::cout << "\nEnter Service Time Variance (sigma^2 in min^2): ";
            double varS;
            std::cin >> varS;
            model = std::make_unique<MG1>(lambda, mu, varS);
        } 
        else if (modelChoice == 4) { // M/G/c
            modelName = "M/G/c";
            std::cout << "\nEnter number of servers (c): ";
            int c = getMenuChoice(1, 100);
            std::cout << "Enter Service Time Variance (sigma_s^2 in min^2): ";
            double varS;
            std::cin >> varS;
            model = std::make_unique<MGC>(lambda, mu, c, varS);
        } 
        else if (modelChoice == 5) { // G/G/1
            modelName = "G/G/1";
            std::cout << "\nEnter Inter-arrival Variance (sigma_a^2 in min^2): ";
            double varA;
            std::cin >> varA;
            std::cout << "Enter Service Variance (sigma_s^2 in min^2): ";
            double varS;
            std::cin >> varS;
            model = std::make_unique<GG1>(lambda, mu, varA, varS);
        } 
        else if (modelChoice == 6) { // G/G/c
            modelName = "G/G/c";
            std::cout << "\nEnter number of servers (c): ";
            int c = getMenuChoice(1, 100);
            std::cout << "Enter Inter-arrival Variance (sigma_a^2 in min^2): ";
            double varA;
            std::cin >> varA;
            std::cout << "Enter Service Variance (sigma_s^2 in min^2): ";
            double varS;
            std::cin >> varS;
            model = std::make_unique<GGC>(lambda, mu, c, varA, varS);
        }

        // Calculate and Format Output Results
        MetricsResult res = model->calculateMetricsInUnit(outUnit);
        std::string unitStr = getUnitString(outUnit);

        std::cout << "\n========================================\n";
        std::cout << "   " << modelName << " PERFORMANCE RESULTS\n";
        std::cout << "========================================\n";
        std::cout << " Standard Lambda (Arrival Rate) : " << lambda << " customers/min\n";
        std::cout << " Standard Mu (Service Rate)     : " << mu << " customers/min\n";
        std::cout << " Server Utilization (rho)       : " << res.rho * 100.0 << " %\n";
        std::cout << " Prob. System Empty (P0)        : " << res.P0 << "\n";
        std::cout << " Avg Customers in Queue (Lq)    : " << res.Lq << " customers\n";
        std::cout << " Avg Customers in System (L)    : " << res.L << " customers\n";
        std::cout << " Avg Wait Time in Queue (Wq)    : " << res.Wq << " " << unitStr << "\n";
        std::cout << " Avg Total Time in System (W)   : " << res.W << " " << unitStr << "\n";
        std::cout << "========================================\n";

    } 
    catch (const std::exception& e) 
    {
        std::cerr << "\n[ERROR]: " << e.what() << std::endl;
    }

    return 0;
}