#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

class FourierSeries {
private:
    const double PI = 3.14159265358979323846;
    std::vector<double> a;  // cosine coefficients
    std::vector<double> b;  // sine coefficients
    double baseFreq;
    int plotWidth;

public:
    FourierSeries(double freq = 1.0, int width = 55)
        : baseFreq(freq), plotWidth(width) {}

    void setCoefficients(const std::vector<double>& a_in, const std::vector<double>& b_in) {
        a = a_in;
        b = b_in;
    }

    // Compute Fourier sum at point x (degrees)
    double compute(unsigned long x) {
        double radians = x * (PI / 180.0);
        double sum = (a.size() > 0 ? a[0] : 0.0); // DC term (a0)

        for (size_t n = 1; n < a.size(); ++n) {
            sum += a[n] * cos(n * baseFreq * radians);
            if (n < b.size())
                sum += b[n] * sin(n * baseFreq * radians);
        }

        // normalize for plotting
        return (sum + 1.0) / 2.0;
    }

    void plot(double y) {
        int spaces = static_cast<int>(y * plotWidth);
        for (int i = 0; i < spaces; ++i) std::cout << " ";
        std::cout << "*\n";
    }
};

int runC2() {
    FourierSeries fs(1.0, 55);

    std::vector<double> a(7, 0.0);  // up to 6 coefficients + a0
    std::vector<double> b(7, 0.0);

    int numTerms;
    std::cout << "Enter number of Fourier terms (up to 6): ";
    std::cin >> numTerms;

    for (int i = 0; i <= numTerms; ++i) {
        std::cout << "Enter a" << i << ": ";
        std::cin >> a[i];
        if (i > 0) {
            std::cout << "Enter b" << i << ": ";
            std::cin >> b[i];
        }
    }

    fs.setCoefficients(a, b);

    unsigned long x = 0;
    while (true) {
        x++;
        double y = fs.compute(x);
        std::cout << std::setw(4) << x << " " << std::fixed << std::setprecision(3) << y << " ";
        fs.plot(y);
    }

    return 0;
}
