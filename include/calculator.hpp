#pragma once

namespace calc{

    class AdvancedCalculator{
        public:
          double add(double num1, double num2) const;
          double subtract(double num1, double num2) const;
          double multiply(double num1, double num2) const;
          double divide(double num1, double num2) const;
          void interface();
    };

}