#ifndef DISTRIBUTION_H
#define DISTRIBUTION_H

#include <cmath>

enum class DistributionType {
    EXPONENTIAL,   // Ca^2 = 1 or Cs^2 = 1
    UNIFORM,       // Requires min (a) and max (b)
    NORMAL,        // Requires standard deviation (stdDev)
    MANUAL         // User directly inputs Variance or C^2
};

class DistributionHelper {

public:
    // Calculates Variance (sigma^2) based on distribution type and user inputs
    static double calculateVariance(DistributionType type, double mean, double param1 = 0.0, double param2 = 0.0) {
        switch (type) 
        {
            case DistributionType::EXPONENTIAL:
                // For exponential, variance = mean^2 (so C^2 = 1)
                return mean * mean;

            case DistributionType::UNIFORM: 
            {
                // param1 = min (a), param2 = max (b)
                // Variance = (b - a)^2 / 12
                return ((param2 - param1) * (param2 - param1)) / 12.0;
            }

            case DistributionType::NORMAL:
                // param1 = standard deviation (stdDev)
                return param1 * param1;

            case DistributionType::MANUAL:
                // param1 = direct variance value passed by user
                return param1;
        }
        return 0.0;
    }

    // Calculates Squared Coefficient of Variation (C^2 = sigma^2 / mean^2)
    static double calculateCoeffOfVariationSq(DistributionType type, double mean, double param1 = 0.0, double param2 = 0.0) {
        if (mean <= 0.0) 
        {
            return 0.0;
        }
        double variance = calculateVariance(type, mean, param1, param2);
        return variance / (mean * mean);
    }
};

#endif // DISTRIBUTION_H