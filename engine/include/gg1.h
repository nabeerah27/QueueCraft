#ifndef GG1_H
#define GG1_H

#include "QueueModel.h"

class GG1 : public QueueModel {
    
private:
    double lambda; // Arrival rate
    double mu;     // Service rate
    double ca2;    // Squared CV for arrival time (Ca^2)
    double cs2;    // Squared CV for service time (Cs^2)

public:
    GG1(double lambda, double mu, double ca2, double cs2);
    MetricsResult calculateMetrics() const override;
    
};

#endif // GG1_H