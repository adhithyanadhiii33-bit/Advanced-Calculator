#include "calculator.hpp"


#include <iostream>
#include <stdexcept>
#include <limits>
#include <cmath>
#include <string>

namespace calc {
          void AdvancedCalculator::interface(){
            std::cout << "Welcome to the Advanced Calculator!\n";
            int opt = 0, factNum = 0, compound_time, period;
            double num1 = 0.0, num2 = 0.0, result = 0.0, sqrtNum = 0.0, base, principal, rate, simple_time;
            int exponent;
            unsigned long long int factResult;
            auto invalidInput = [](const std::string& s){
              if(std::cin.eof()){
                std::cout << "\nExiting.\n";
                return true;
              }
              std::cin.clear();

              std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

              std::cerr << "Error: " << s << "\n";
              
              return false;
            };
            do{
              std::cout << "\nPlease Select an Operation:\n";
              std::cout << "1:Add\n2:Subtract\n3:Multiply\n4:Divide\n5:Square root\n6:Factorial\n7:Power\n8:Simple interest\n9:Compound interest\n10:Exit\n";
              std::cout << "Enter choice (1-10): ";
              std::cin >> opt;
              if(std::cin.fail()){
                if(invalidInput("Invalid option input.")){
                  break;
                }else{
                  continue;
                }
              }
              if(opt == 10){
                break;
              }
              if(opt <= 0 || opt > 10){
                std::cerr << "Enter a number within range 1 to 10.\n";
                continue;
              }else if(opt >= 1 && opt <= 4){
                std::cout << "Enter first number: ";
                std::cin >> num1;
                if(std::cin.fail()){
                  if(invalidInput("Invalid first number input.")){
                    break;
                  }else{
                    continue;
                  }
                }
                std::cout << "Enter second number: ";
                std::cin >> num2;
                if(std::cin.fail()){
                if(invalidInput("Invalid second number input.")){
                  break;
                }else{
                  continue;
                }
                }
              }else if(opt == 5 || opt == 6){
                if(opt == 5){
                  std::cout << "Enter a number to find its square root: ";
                  std::cin >> sqrtNum;
                  if(std::cin.fail()){
                    if(invalidInput("Invalid input to find square root.")){
                      break;
                    }else{
                      continue;
                    }
                  }
                }else{
                  std::cout << "Enter a number to find its factorial: ";
                  std::cin >> factNum;
                  if(std::cin.fail()){
                    if(invalidInput("Invalid input to find factorial.")){
                      break;
                    }else{
                      continue;
                    }
                  }
                }
              }else if(opt == 7){
                std::cout << "Enter base: ";
                std::cin >> base;
                if(std::cin.fail()){
                  if(invalidInput("Invalid input of base.")){
                    break;
                  }else{
                    continue;
                  }
                }

                std::cout << "Enter exponent: ";
                std::cin >> exponent;
                if(std::cin.fail()){
                  if(invalidInput("Invalid input of exponent.")){
                    break;
                  }else{
                    continue;
                  }
                }
              }else if(opt == 8 || opt == 9){
                std::cout << "Enter principal: ";
                std::cin >> principal;
                if(std::cin.fail()){
                  if(invalidInput("Invalid input of principal.")){
                    break;
                  }else{
                    continue;
                  }
                }
                
                std::cout << "Enter rate in percentage: ";
                std::cin >> rate;
                if(std::cin.fail()){
                  if(invalidInput("Invalid input of rate.")){
                    break;
                  }else{
                    continue;
                  }
                }

                if(opt == 8){
                  std::cout << "Enter time(years): ";
                  std::cin >> simple_time;
                  if(std::cin.fail()){
                    if(invalidInput("Invalid input of time.")){
                      break;
                    }else{
                      continue;
                    } 
                  }
                }else{
                  std::cout << "Enter time(years): ";
                  std::cin >> compound_time;
                  if(std::cin.fail()){
                    if(invalidInput("Invalid input of time.")){
                      break;
                    }else{
                      continue;
                    }
                  }

                  std::cout << "Enter period: ";
                  std::cin >> period;
                  if(std::cin.fail()){
                    if(invalidInput("Invalid input of period.")){
                      break;
                    }else{
                      continue;
                    }
                  }
                }
              }
              
              
              
              try{
                switch(opt){
                case 1: 
                  result = add(num1,num2);
                  std::cout << "Result: " << num1 << " + " << num2 << " = " << result;
                  std::cout << "\n---\n";
                  break;
                
                case 2: 
                  result = subtract(num1, num2);
                  std::cout << "Result: " << num1 << " - " << num2 << " = " << result;
                  std::cout << "\n---\n";
                  break;

                case 3: 
                  result = multiply(num1, num2);
                  std::cout << "Result: " << num1 << " * " << num2 << " = " << result;
                  std::cout << "\n---\n";
                  break;

                case 4:
                   result = divide(num1, num2);
                   std::cout << "Result: " << num1 << " / " << num2 << " = " << result;
                   std::cout << "\n---\n";
                  break;

                case 5:
                  result = square_root(sqrtNum);
                  std::cout << "Result: Square root of " << sqrtNum << " is " << result;
                  std::cout << "\n---\n"; 
                  break;

                case 6:
                  factResult = factorial(factNum);
                  std::cout << "Result: Factorial of " << factNum << " is " << factResult;
                  std::cout << "\n---\n";
                  break;

                case 7:
                  result = power(base, exponent);
                  std::cout << "Result: " << base << "^" << exponent << " is " << result;
                  std::cout << "\n---\n";
                  break;

                case 8:
                  result = simple_interest(principal, rate, simple_time);
                  std::cout << "Result: Simple interest is " << result;
                  std::cout << "\n---\n";
                  break;

                case 9:
                 result = compound_interest(principal, rate, compound_time, period);
                 std::cout << "Result: Final compound amount is " << result;
                 std::cout << "\n---\n";
                 break;
                }
              }
              catch(const std::exception& e){
                std::cerr << "Error: " << e.what() << "\n";
              }
            
            
            }while(opt != 10);
          }
          double AdvancedCalculator::add(double num1, double num2) const{
            return num1+num2;
          }

          double AdvancedCalculator::subtract(double num1, double num2) const{
            return num1-num2;
          }

          double AdvancedCalculator::multiply(double num1, double num2) const{
            return num1*num2;
          }

          double AdvancedCalculator::divide(double num1, double num2) const{
            if(num2==0){
                throw std::invalid_argument("Not divisible by zero.");
            }else{
              return num1/num2;
            }
          }

          double AdvancedCalculator::square_root(double num) const{
            if(num==0){
              return 0;
            }

            if(num < 0){
              throw std::invalid_argument("Number should be non negative");
            }

            double current_approximation = 10, previous_approximation = 0, tol = 1e-9;

            while(std::fabs(previous_approximation - current_approximation) >= tol){
              previous_approximation = current_approximation;
              current_approximation = 0.5*(current_approximation + (num/current_approximation));
            }

            return current_approximation;
            
          }

          unsigned long long int AdvancedCalculator::factorial(int num) const{
            if(num < 0 ){
              throw std::invalid_argument("Number should be non negative.");
            }

            if(num > 20){
              throw std::overflow_error("Number should be less than or equal to 20.");
            }

            if(num == 0){
              return 1;
            }
            
            if(num == 1){
              return 1;
            }

            return num*factorial(num - 1);
          }

          double AdvancedCalculator::power(double base, int exponent) const{
            long long exp = exponent;
            bool isNegative = false;
           
            if(base == 0 && exp < 0){
              throw std::invalid_argument("Base can't be 0 and exponent can't be negative at same time.");
            }
            
            if(exp == 0){
              return 1;
            }

             if(exp < 0){
              isNegative = true;
              exp = -exp;
            }

            double result = 1;
            for(long long i = 1; i <= exp; i++){
              result *= base;
            }

            if(isNegative){
              return 1.0 / result;
            }

            return result;
          }

          double AdvancedCalculator::simple_interest(double principal, double rate, double time) const{
            if(principal < 0 || rate < 0 || time < 0){
              throw std::invalid_argument("Values can't be negative.");
            }else{
              return (principal * rate * time)/100;
            }
          }

          double AdvancedCalculator::compound_interest(double principal, double rate, int time, int period) const{
            rate = rate / 100;
            if(principal < 0 || rate < 0 || time < 0 || period <=0){
              throw std::invalid_argument("Invalid input");
            }
            
            double compoundAmount = principal*(power((1+(rate/period)), time*period));
            
            return compoundAmount;
          }
}