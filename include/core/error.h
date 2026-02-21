#pragma once
#include <stdexcept>
#include <string>

namespace astro
{

    class AstroError : public std::runtime_error
    {
    public:
        explicit AstroError(const std::string &msg) : std::runtime_error(msg) {}
    };

} // namespace astro
