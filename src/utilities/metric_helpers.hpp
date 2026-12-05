#pragma once

#include <cmath>
#include <initializer_list>
#include <optional>
#include <iostream>
#include "json.hpp"

using json = nlohmann::json;

namespace metric_helpers
{
    using Metric = std::optional<double>;

    // Represent non-finite results as unavailable.
    inline Metric finite(double value)
    {
        if (!std::isfinite(value))
            return std::nullopt;
        return value;
    }

    // Require every input, including inputs whose measured value is zero.
    inline Metric sum(std::initializer_list<Metric> values)
    {
        double result = 0.0;
        for (const auto &value : values)
        {
            if (!value)
                return std::nullopt;
            result += *value;
        }
        return finite(result);
    }

    inline Metric scale(const Metric &value, double factor)
    {
        if (!value)
            return std::nullopt;
        return finite(*value * factor);
    }

    // hit_rate must be a percentage in [0, 100].
    // The result retains the unit of amount, for example sectors or bytes.
    inline Metric missed(const Metric &amount, const Metric &hit_rate)
    {
        if (!amount)
            return std::nullopt;
        if (*amount == 0.0)
            return 0.0;
        if (!hit_rate)
            return std::nullopt;
        return finite(*amount * (1.0 - *hit_rate / 100.0));
    }

    // Require a positive denominator for metric normalization.
    // Use factor = 100.0 to express the ratio as a percentage.
    inline Metric ratio(const Metric &numerator, const Metric &denominator, double factor = 1.0)
    {
        if (!numerator || !denominator || *denominator <= 0.0)
            return std::nullopt;
        return finite(factor * *numerator / *denominator);
    }

    // Print unavailable or non-finite values as N/A.
    // Append the unit only when a valid numeric value is available.
    inline void print(const Metric &value, const char *unit = "")
    {
        if (!value || !std::isfinite(*value))
        {
            std::cout << "N/A";
            return;
        }

        std::cout << *value << unit;
    }

    // Print one quantity, preserving unavailable values as N/A.
    inline void print_quantity(const char *label, const Metric &value, const char *unit = "") 
    {
        std::cout << label;
        print(value, unit);
        std::cout << std::endl;
    };

    // Serialize unavailable or non-finite metric values as JSON null.
    inline json metric_to_json(const Metric &value)
    {
        if (!value || !std::isfinite(*value))
            return nullptr;

        return *value;
    }

    // Subtract two available values.
    inline Metric difference(const Metric &left, const Metric &right)
    {
        if (!left || !right)
            return std::nullopt;
        return finite(*left - *right);
    }
}