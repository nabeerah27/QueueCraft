#ifndef MM1_H
#define MM1_H

#include "QueueModel.h"

class MM1 : public QueueModel {

private:
    double lambda; // Arrival rate
    double mu;     // Service rate

public:
    MM1(double lambda, double mu);
    MetricsResult calculateMetrics() const override;
    
};

#endif // MM1_H