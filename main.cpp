#include <emscripten/bind.h>
#include <unordered_map>
#include <string>
#include <algorithm>

using namespace emscripten;

// hard-coded rates, base = USD
static std::unordered_map<std::string, double> rates = {
    {"USD", 1.0},
    {"INR", 83.0},
    {"EUR", 0.92},
    {"GBP", 0.78},
    {"JPY", 150.0},
};

std::string toUpper(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(),
                   [](unsigned char c){ return std::toupper(c); });
    return r;
}

// This function will be callable from JavaScript
double convertCurrency(double amount, std::string from, std::string to) {
    from = toUpper(from);
    to   = toUpper(to);

    if (!rates.count(from) || !rates.count(to)) {
        // unsupported currency; just return -1 as error flag
        return -1.0;
    }

    double amountInUsd = amount / rates[from];
    double converted   = amountInUsd * rates[to];
    return converted;
}

// Bind the function so JS can call it
EMSCRIPTEN_BINDINGS(currency_module) {
    function("convertCurrency", &convertCurrency);
}
