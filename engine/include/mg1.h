#ifndef MG1_H
#define MG1_H

#include "QueueModel.h"

class MG1 : public QueueModel {

private:
    double lambda;    // Arrival rate
    double mu;        // Service rate
    double serviceVar; // Service time variance (sigma^2)

public:
    MG1(double lambda, double mu, double serviceVar);
    MetricsResult calculateMetrics() const override;
    
};

#endif // MG1_H