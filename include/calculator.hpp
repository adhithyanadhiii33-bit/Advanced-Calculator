#pragma once

namespace calc{

    class AdvancedCalculator{
        public:
          double add(double num1, double num2) const;
          double subtract(double num1, double num2) const;
          double multiply(double num1, double num2) const;
          double divide(double num1, double num2) const;
          double square_root(double num) const;
          unsigned long long int factorial(int num) const;
          double power(double base, int exponent) const;
          double simple_interest(double principal, double rate, double time) const;
          double compound_interest(double principal,  double rate, int time, int period) const;
          void interface();
    };

}