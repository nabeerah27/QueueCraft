#include "QueueValidator.h"
#include <stdexcept>

double QueueValidator::processAndValidateRate(double rawValue, InputFormat format, const std::string& paramName) {
    // Range check first
    validatePositive(rawValue, paramName);

    // Perform conversion if necessary
    if (format == InputFormat::MEAN_TIME) 
    {
        return 1.0 / rawValue; // Convert Mean Time to Rate
    }

    return rawValue; // Already a Rate
}

void QueueValidator::validatePositive(double value, const std::string& paramName) {
    if (value <= 0.0) 
    {
        throw std::invalid_argument(paramName + " must be strictly greater than 0.");
    }
}

void QueueValidator::validateServerCount(int serverCount) {
    if (serverCount < 1) 
    {
        throw std::invalid_argument("Server count must be at least 1.");
    }
}

void QueueValidator::validateStability(double arrivalRate, double serviceRate, const std::string& modelName) {
    validateStability(arrivalRate, serviceRate, 1, modelName);
}

void QueueValidator::validateStability(double arrivalRate, double serviceRate, int serverCount, const std::string& modelName) {
    double totalServiceCapacity = serverCount * serviceRate;
    double rho = arrivalRate / totalServiceCapacity;

    if (rho >= 1.0) 
    {
        throw SystemUnstableException(
            "[" + modelName + " Error] System is unstable (Traffic Intensity rho = " + 
            std::to_string(rho) + " >= 1.0). " +
            "Arrival rate (" + std::to_string(arrivalRate) + ") must be less than total service capacity (" + 
            std::to_string(totalServiceCapacity) + ")."
        );
    }
}