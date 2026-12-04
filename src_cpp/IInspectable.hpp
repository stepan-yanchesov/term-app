#pragma once

#include <string>

namespace seaport
{
    class IInspectable
    {
    public:
        virtual ~IInspectable() = default;

        virtual std::string PerformInspection() = 0;
        [[nodiscard]] virtual bool IsInspectionPassed() const = 0;
    };
}