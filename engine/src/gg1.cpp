#include "gg1.h"
#include "QueueValidator.h"

GG1::GG1(double lambda, double mu, double ca2, double cs2) {

    QueueValidator::validatePositive(lambda, "Arrival Rate (lambda)");
    QueueValidator::validatePositive(mu, "Service Rate (mu)");
    QueueValidator::validatePositive(ca2, "Ca^2");
    QueueValidator::validatePositive(cs2, "Cs^2");

    this -> lambda = lambda;
    this -> mu = mu;
    this -> ca2 = ca2;
    this -> cs2 = cs2;

    QueueValidator::validateStability(this -> lambda, this -> mu, "G/G/1");
}

MetricsResult GG1::calculateMetrics() const {

    double rho = lambda / mu;
    double P0 = 1.0 - rho;

    // Lq = [ rho^2 * (1 + Cs^2) * (Ca^2 + rho^2 * Cs^2) ] / [ 2 * (1 - rho) * (1 + rho^2 * Cs^2) ]
    double rhoSq = rho * rho;
    double numerator = rhoSq * (1.0 + cs2) * (ca2 + rhoSq * cs2);
    double denominator = 2.0 * (1.0 - rho) * (1.0 + rhoSq * cs2);
    double Lq = numerator / denominator;

    return populateMetricsFromLq(Lq, lambda, mu, 1, P0);
}