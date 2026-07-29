#include "mm1.h"
#include "QueueValidator.h"

MM1::MM1(double lambda, double mu) {

    QueueValidator::validatePositive(lambda, "Arrival Rate (lambda)");
    QueueValidator::validatePositive(mu, "Service Rate (mu)");

    this -> lambda = lambda;
    this -> mu = mu;

    QueueValidator::validateStability(this -> lambda, this -> mu, "M/M/1");

}

MetricsResult MM1::calculateMetrics() const {

    double rho = lambda / mu;
    double P0 = 1.0 - rho;

    // Lq = rho^2 / (1 - rho)
    double Lq = (rho * rho) / (1.0 - rho);

    // Calculates Wq, W, and L via Little's Law automatically
    return populateMetricsFromLq(Lq, lambda, mu, 1, P0);
    
}