#ifndef MMC_H
#define MMC_H

#include "QueueModel.h"

class MMC : public QueueModel {

private:
    double lambda; // Arrival rate
    double mu;     // Service rate
    int c;         // Number of parallel servers

public:
    MMC(double lambda, double mu, int c);
    MetricsResult calculateMetrics() const override;
    
};

#endif // MMC_H