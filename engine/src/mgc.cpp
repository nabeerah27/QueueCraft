#include "../include/mgc.h"
#include "../include/mmc.h"
#include "QueueValidator.h"

MGC::MGC(double lambda, double mu, int c, double cs2) {

    QueueValidator::validatePositive(lambda, "Arrival Rate (lambda)");
    QueueValidator::validatePositive(mu, "Service Rate (mu)");
    QueueValidator::validateServerCount(c);
    QueueValidator::validatePositive(cs2, "Cs^2");

    this -> lambda = lambda;
    this -> mu = mu;
    this -> c = c;
    this -> cs2 = cs2;

    QueueValidator::validateStability(this -> lambda, this -> mu, this -> c, "M/G/s");
}

MetricsResult MGC::calculateMetrics() const {

    // Obtain baseline metrics from standard M/M/s model
    MMC baseMmc(lambda, mu, c);
    MetricsResult mmcRes = baseMmc.calculateMetrics();

    // Adjustment factor: Adj = (Ca^2 + Cs^2) / 2 where Ca^2 = 1.0 for Poisson arrivals
    double ca2 = 1.0;
    double adj = (ca2 + cs2) / 2.0;

    // Wq^(M/G/s) ≈ Adj * Wq^(M/M/s)
    double Wq = adj * mmcRes.Wq;

    // Calculate remaining metrics via Little's Law using Wq
    return populateMetricsFromWq(Wq, lambda, mu, c, mmcRes.P0);
}