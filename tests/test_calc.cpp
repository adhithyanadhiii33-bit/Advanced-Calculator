#include "calculator.hpp"

#include <cmath>
#include <iostream>
#include <string>
#include <stdexcept>

namespace{

const calc::AdvancedCalculator test;

bool nearly_equal(double actual, double expected, double tol = 1e-9){
    return std::fabs(actual - expected) < tol;
}

bool expect_value(const double actual, double expected, const std::string& name){
    if(!nearly_equal(actual, expected)){
        std::cerr << "[Fail] " << name << ": expected " << expected << ", got " << actual << '\n';
        return false;
    }
    return true;
}
bool test_positive_integers(){
    const int a = 3, b = 4;
    bool ok = true;
       
    if(!expect_value(test.add(a,b), 7, "positive addition")) ok = false;
    if(!expect_value(test.subtract(a,b), -1, "positive subtraction")) ok = false;
    if(!expect_value(test.multiply(a,b), 12, "positive multiplication")) ok = false;
    if(!expect_value(test.divide(a,b), 0.75, "positive division")) ok = false;

    return ok;
}

bool test_negative_numbers(){
    const int a = -12, b = -3;
    bool ok = true;

    if(!expect_value(test.add(a,b), -15, "negative addition")) ok = false;
    if(!expect_value(test.subtract(a,b), -9, "negative subtraction")) ok = false;
    if(!expect_value(test.multiply(a,b), 36, "negative multipliction")) ok = false;
    if(!expect_value(test.divide(a,b), 4, "negative division")) ok = false;
    
    return ok;
}

bool test_zero(){
    const int a = 3, b = 0;
    bool ok = true;
    bool zeroDivision = false;
    if(!expect_value(test.add(a,b), 3, "zero addition")) ok = false;
    if(!expect_value(test.subtract(a,b), 3, "zero subtraction")) ok = false;
    if(!expect_value(test.multiply(a,b), 0, "zero multiplication")) ok = false;
    try{
        test.divide(a,b);
    }catch(const std::invalid_argument&){
        zeroDivision = true;
    }

    if(!zeroDivision){
        ok = false;
        std::cerr << "[Fail]" << ": Failed to handle division by zero.\n";
    }
    return ok;
}

bool test_decimal_numbers(){
    const double a = 11.0, b = 5.5;
    bool ok = true;

    if(!expect_value(test.add(a,b), 16.5, "decimal addition")) ok = false;
    if(!expect_value(test.subtract(a,b), 5.5, "decimal subtraction")) ok = false;
    if(!expect_value(test.multiply(a,b), 60.5, "decimal multiplication")) ok = false;
    if(!expect_value(test.divide(a,b), 2, "decimal division")) ok = false;

    return ok;
}

}

int main(){
    int failures = 0;
    if(!test_positive_integers()) ++failures;
    if(!test_negative_numbers()) ++failures;
    if(!test_zero()) ++failures;
    if(!test_decimal_numbers()) ++failures;

    if(failures == 0){
        std::cout << "All test_calc passed.\n";
        return 0;
    }
    std::cerr << failures << " test group(s) failed.\n";
    return 1;
}