#include "calculator.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <string>
#include <stdexcept>

namespace{

const calc::AdvancedCalculator test;

bool nearly_equal(double actual, double expected, double tol = 1e-6){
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

bool test_square_root(){
    const double a = 4;
    bool ok = true;
    bool errorCheck = false;

    if(!expect_value(test.square_root(0), 0, "square root of 0")) ok = false;
    if(!expect_value(test.square_root(a), 2, "square root of n")) ok = false;
    if(!expect_value(test.square_root(2), 1.414213, "square root of non perfect squares")) ok = false;
    try{
        test.square_root(-1);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": Failed to handle negative numbers.\n";
    }

    return ok;
}

bool test_factorial(){
    const int a = 5;
    bool ok = true;
    bool errorCheck = false;

    if(!expect_value(test.factorial(0), 1, "factorial of zero")) ok = false;
    if(!expect_value(test.factorial(1), 1, "factorial of one")) ok = false;
    if(!expect_value(test.factorial(a), 120, "factorial of n")) ok = false;
    try{
        test.factorial(-1);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative numbers.\n";
    }

    errorCheck = false;

    try{
        test.factorial(21);
    }catch(const std::overflow_error&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle numbers greater than 20.\n";
    }

    return ok;
}

bool test_power(){
    
    bool ok = true;
    bool errorCheck = false;
    if(!expect_value(test.power(3,0), 1, "zero  exponent")) ok = false;
    if(!expect_value(test.power(3, 2), 9, "positive exponent")) ok = false;
    if(!expect_value(test.power(3,-2), 1.0 / 9.0, "negative exponent")) ok = false;
    try{
        test.power(0,-1);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle zero base and negative exponent.\n";
    }

    return ok;
}

bool test_simple_interest(){
    bool ok = true;
    bool errorCheck = false;
    if(!expect_value(test.simple_interest(10000,50,3), 15000, "simple interest")) ok = false;
    try{
        test.simple_interest(-1000,50,5);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative principal amount.\n";
    }

    errorCheck = false;

    try{
        test.simple_interest(10000,-50,3);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative percentage value.\n";
    }

    errorCheck = false;

    try{
        test.simple_interest(10000,50,-3);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative time value.\n";
    }

    return ok;
}

bool test_compound_interest(){
    bool ok = true;
    bool errorCheck = false;
    if(!expect_value(test.compound_interest(1000,10,2,2), 1215.50625, "compound interest")) ok = false;
    try{
        test.compound_interest(-1000,50,5,3);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative principal amount.\n";
    }

    errorCheck = false;

    try{
        test.compound_interest(10000,-50,3,3);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative percentage value.\n";
    }

    errorCheck = false;

    try{
        test.compound_interest(10000,50,-3,3);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative time value.\n";
    }

    errorCheck = false;

    try{
        test.compound_interest(10000,50,3,-3);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle negative period value.\n";
    }

    errorCheck = false;

    try{
        test.compound_interest(10000,50,3,0);
    }catch(const std::invalid_argument&){
        errorCheck = true;
    }

    if(!errorCheck){
        ok = false;
        std::cerr << "[FAIL]" << ": failed to handle zero period value.\n";
    }

    return ok;
}

}

int main(){
    int failures = 0;
    if(!test_positive_integers()) ++failures;
    if(!test_negative_numbers()) ++failures;
    if(!test_zero()) ++failures;
    if(!test_decimal_numbers()) ++failures;
    if(!test_square_root()) ++failures;
    if(!test_factorial()) ++failures;
    if(!test_power()) ++failures;
    if(!test_simple_interest()) ++failures;
    if(!test_compound_interest()) ++failures;

    if(failures == 0){
        std::cout << "All test_calc passed.\n";
        return 0;
    }
    std::cerr << failures << " test group(s) failed.\n";
    return 1;
}