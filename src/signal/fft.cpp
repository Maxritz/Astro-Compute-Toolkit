#include "../../include/signal/fft.h"
#include <cmath>

namespace astro
{

    static size_t reverse_bits(size_t x, int bits)
    {
        size_t y = 0;
        for (int i = 0; i < bits; ++i)
        {
            y = (y << 1) | (x & 1);
            x >>= 1;
        }
        return y;
    }

    static void fft_core(std::vector<std::complex<double>> &a, bool inv)
    {
        size_t n = a.size();
        int bits = 0;
        while ((1u << bits) < n)
            bits++;
        for (size_t i = 0; i < n; ++i)
        {
            size_t j = reverse_bits(i, bits);
            if (i < j)
                std::swap(a[i], a[j]);
        }
        for (size_t len = 2; len <= n; len <<= 1)
        {
            double ang = 2 * M_PI / len * (inv ? -1 : 1);
            std::complex<double> wlen(cos(ang), sin(ang));
            for (size_t i = 0; i < n; i += len)
            {
                std::complex<double> w(1);
                for (size_t j = 0; j < len / 2; ++j)
                {
                    auto u = a[i + j];
                    auto v = a[i + j + len / 2] * w;
                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;
                    w *= wlen;
                }
            }
        }
        if (inv)
        {
            for (auto &x : a)
                x /= n;
        }
    }

    std::vector<std::complex<double>> FFT::forward(const std::vector<std::complex<double>> &input)
    {
        std::vector<std::complex<double>> a = input;
        fft_core(a, false);
        return a;
    }

    std::vector<std::complex<double>> FFT::inverse(const std::vector<std::complex<double>> &input)
    {
        std::vector<std::complex<double>> a = input;
        fft_core(a, true);
        return a;
    }

} // namespace astro
