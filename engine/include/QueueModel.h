#ifndef QUEUE_MODEL_H
#define QUEUE_MODEL_H

#include "TimeUnit.h"

struct MetricsResult {
    double L;   // Avg customers in system
    double Lq;  // Avg customers in queue
    double W;   // Avg time in system
    double Wq;  // Avg time in queue
    double rho; // Server utilization
    double P0;  // Probability of empty system
};

class QueueModel {
protected:
    MetricsResult populateMetricsFromLq(double Lq, double lambda, double mu, int c = 1, double customP0 = -1.0) const {
        MetricsResult res;
        res.Lq = Lq;
        res.rho = lambda / (mu * c);

        if (customP0 >= 0.0) {
            res.P0 = customP0;
        } else {
            res.P0 = 1.0 - res.rho;
        }

        res.Wq = res.Lq / lambda;
        res.W = res.Wq + (1.0 / mu);
        res.L = lambda * res.W;

        return res;
    }

    MetricsResult populateMetricsFromWq(double Wq, double lambda, double mu, int c = 1, double customP0 = -1.0) const {
        MetricsResult res;
        res.Wq = Wq;
        res.rho = lambda / (mu * c);

        if (customP0 >= 0.0) {
            res.P0 = customP0;
        } else {
            res.P0 = 1.0 - res.rho;
        }

        res.Lq = lambda * res.Wq;
        res.W = res.Wq + (1.0 / mu);
        res.L = lambda * res.W;

        return res;
    }
    

public:
    virtual ~QueueModel() = default;
    virtual MetricsResult calculateMetrics() const = 0;

    // Helper method to convert W and Wq from baseline MINUTES to target output unit
    MetricsResult calculateMetricsInUnit(TimeUnit outputUnit) const {
        
        MetricsResult baseRes = calculateMetrics(); // Run core math (in minutes)

        // Convert time metrics (W and Wq) from MINUTES to user's desired output unit
        baseRes.W = TimeConverter::fromMinutes(baseRes.W, outputUnit);
        baseRes.Wq = TimeConverter::fromMinutes(baseRes.Wq, outputUnit);

        // L, Lq, rho, and P0 remain unchanged as they are unitless ratios/counts
        return baseRes;
    }
};

#endif // QUEUE_MODEL_H