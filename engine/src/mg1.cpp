#include "mg1.h"
#include "QueueValidator.h"

MG1::MG1(double lambda, double mu, double serviceVar) {

    QueueValidator::validatePositive(lambda, "Arrival Rate (lambda)");
    QueueValidator::validatePositive(mu, "Service Rate (mu)");
    QueueValidator::validatePositive(serviceVar, "Service Time Variance");

    this -> lambda = lambda;
    this -> mu = mu;
    this -> serviceVar = serviceVar;

    QueueValidator::validateStability(this -> lambda, this -> mu, "M/G/1");
} 

MetricsResult MG1::calculateMetrics() const {

    double rho = lambda / mu;
    double P0 = 1.0 - rho;

    // Lq = (lambda^2 * sigma_s^2 + rho^2) / [2 * (1 - rho)]
    double numerator = (lambda * lambda * serviceVar) + (rho * rho);
    double denominator = 2.0 * (1.0 - rho);
    double Lq = numerator / denominator;

    return populateMetricsFromLq(Lq, lambda, mu, 1, P0);
}