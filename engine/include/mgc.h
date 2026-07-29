#ifndef MGC_H
#define MGC_H

#include "QueueModel.h"

class MGC : public QueueModel {

private:
    double lambda; // Arrival rate
    double mu;     // Service rate
    int c;         // Number of parallel servers
    double cs2;    // Squared Coefficient of Variation for service time (Cs^2)

public:
    MGC(double lambda, double mu, int c, double cs2);
    MetricsResult calculateMetrics() const override;
    
};

#endif // MGC_H