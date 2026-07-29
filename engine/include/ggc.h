#ifndef GGC_H
#define GGC_H

#include "QueueModel.h"

class GGC : public QueueModel {

private:
    double lambda; // Arrival rate
    double mu;     // Service rate
    int c;         // Number of parallel servers
    double ca2;    // Squared CV for arrival time (Ca^2)
    double cs2;    // Squared CV for service time (Cs^2)

public:
    GGC(double lambda, double mu, int c, double ca2, double cs2);
    MetricsResult calculateMetrics() const override;
    
};

#endif // GGC_H