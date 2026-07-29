#ifndef QUEUE_VALIDATOR_H
#define QUEUE_VALIDATOR_H

#include <string>
#include <stdexcept>

enum class InputFormat {
    RATE,     // Value is directly Lambda or Mu
    MEAN_TIME // Value is Mean Inter-arrival or Service time (1/Lambda or 1/Mu)
};

class SystemUnstableException : public std::runtime_error {

public:
    explicit SystemUnstableException(const std::string& msg) : std::runtime_error(msg) { }

};

class QueueValidator {

public:
    // Process input format (convert Mean Time to Rate if needed) and check positivity
    static double processAndValidateRate(double rawValue, InputFormat format, const std::string& paramName);

    // Value checks
    static void validatePositive(double value, const std::string& paramName);
    static void validateServerCount(int c);

    // Stability checks (rho < 1.0)
    static void validateStability(double lambda, double mu, const std::string& modelName);
    static void validateStability(double lambda, double mu, int c, const std::string& modelName);
    
};

#endif // QUEUE_VALIDATOR_H