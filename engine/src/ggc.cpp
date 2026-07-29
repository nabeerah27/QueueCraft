#include "../include/ggc.h"
#include "../include/mmc.h"
#include "QueueValidator.h"

GGC::GGC(double lambda, double mu, int c, double ca2, double cs2) {

    QueueValidator::validatePositive(lambda, "Arrival Rate (lambda)");
    QueueValidator::validatePositive(mu, "Service Rate (mu)");
    QueueValidator::validateServerCount(c);
    QueueValidator::validatePositive(ca2, "Ca^2");
    QueueValidator::validatePositive(cs2, "Cs^2");

    this -> lambda = lambda;
    this -> mu = mu;
    this -> c = c;
    this -> ca2 = ca2;
    this -> cs2 = cs2;

    QueueValidator::validateStability(this -> lambda, this -> mu, this -> c, "G/G/s");
}

MetricsResult GGC::calculateMetrics() const {

    // Obtain baseline metrics from standard M/M/s model
    MMC baseMmc(lambda, mu, c);
    MetricsResult mmcRes = baseMmc.calculateMetrics();

    // Adjustment factor: Adj = (Ca^2 + Cs^2) / 2
    double adj = (ca2 + cs2) / 2.0;

    // Wq^(G/G/s) ≈ Adj * Wq^(M/M/s)
    double Wq = adj * mmcRes.Wq;

    // Calculate remaining metrics via Little's Law using Wq
    return populateMetricsFromWq(Wq, lambda, mu, c, mmcRes.P0);
}