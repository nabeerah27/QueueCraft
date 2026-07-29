#ifndef TIME_UNIT_H
#define TIME_UNIT_H

enum class TimeUnit {
    SECONDS,
    MINUTES,
    HOURS
};

enum class InputType {
    RATE, // Customers per unit time (e.g., 5 per hour)
    MEAN  // Time per customer (e.g., 12 minutes per customer)
};

class TimeConverter {
    
public:
    // Converts any time duration into baseline MINUTES
    static double toMinutes(double value, TimeUnit unit) {
        switch (unit) 
        {
            case TimeUnit::SECONDS: return value / 60.0;
            case TimeUnit::MINUTES: return value;
            case TimeUnit::HOURS:   return value * 60.0;
        }
        return value;
    }

    // Converts a duration in MINUTES into the user's target output unit
    static double fromMinutes(double minutesValue, TimeUnit targetUnit) {
        switch (targetUnit) 
        {
            case TimeUnit::SECONDS: return minutesValue * 60.0;
            case TimeUnit::MINUTES: return minutesValue;
            case TimeUnit::HOURS:   return minutesValue / 60.0;
        }
        return minutesValue;
    }

    // Converts arrival/service input into a standard RATE per MINUTE (lambda / mu)
    static double toStandardRate(double value, InputType type, TimeUnit unit) {

        if (type == InputType::RATE) 
        {
            // e.g., 60 customers/hour -> 60 / 60 = 1 customer/minute
            double minutesInUnit = toMinutes(1.0, unit);
            return value / minutesInUnit;
        } 
        else
        {
            // MEAN input: e.g., 30 seconds per customer -> 0.5 minutes
            // Rate = 1 / Mean = 1 / 0.5 = 2 customers/minute
            double meanInMinutes = toMinutes(value, unit);
            return 1.0 / meanInMinutes;
        }
    }
};

#endif // TIME_UNIT_H