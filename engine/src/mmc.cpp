#include "../include/mmc.h"
#include "QueueValidator.h"
#include <cmath>

static double factorial(int n) {

    double res = 1.0;
    for (int i = 1; i <= n; ++i) 
    {
        res *= i;
    }
    return res;
}

MMC::MMC(double lambda, double mu, int c) {

    QueueValidator::validatePositive(lambda, "Arrival Rate (lambda)");
    QueueValidator::validatePositive(mu, "Service Rate (mu)");
    QueueValidator::validateServerCount(c);

    this -> lambda = lambda;
    this -> mu = mu;
    this -> c = c;

    QueueValidator::validateStability(this -> lambda, this -> mu, this -> c, "M/M/s");
} 

MetricsResult MMC::calculateMetrics() const {

    double rho = lambda / (mu * c);
    double r = lambda / mu;

    double sum = 0.0;
    for (int n = 0; n < c; ++n) 
    {
        sum += std::pow(r, n) / factorial(n);
    }

    double lastTerm = (std::pow(r, c) / factorial(c)) * (1.0 / (1.0 - rho));
    double P0 = 1.0 / (sum + lastTerm);

    double numerator = std::pow(r, c) * rho;
    double denominator = factorial(c) * std::pow((1.0 - rho), 2);
    double Lq = P0 * (numerator / denominator);

    return populateMetricsFromLq(Lq, lambda, mu, c, P0);
}