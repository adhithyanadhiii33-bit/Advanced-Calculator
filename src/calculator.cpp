#include "calculator.hpp"

#include <iostream>
#include <stdexcept>
#include <limits>

namespace calc {
          void AdvancedCalculator::interface(){
            std::cout << "Welcome to the Advanced Calculator!\n";
            int opt = 0;
            double num1 = 0.0, num2 = 0.0, result = 0.0;
            do{
              std::cout << "\nPlease Select an Operation:\n";
              std::cout << "1:Add\n2:Subtract\n3:Multiply\n4:Divide\n5:Exit\n";
              std::cout << "Enter choice (1-5): ";
              std::cin >> opt;
              if(std::cin.fail()){

                std::cin.clear();

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                std::cerr << "Error: Invalid option input.\n";
                continue;
              }
              if(opt == 5){
                break;
              }
              if(opt <= 0 || opt > 5){
                std::cerr << "Enter a number within range 1 to 5.\n";
                continue;
              }
              std::cout << "Enter first number: ";
              std::cin >> num1;
              if(std::cin.fail()){

                std::cin.clear();

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                std::cerr << "Error: Invalid first number input.\n";
                continue;
              }
              std::cout << "Enter second number: ";
              std::cin >> num2;
              if(std::cin.fail()){

                std::cin.clear();

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                std::cerr << "Error: Invalid second number input.\n";
                continue;
              }
              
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
                  try{
                  result=divide(num1, num2);
                  std::cout << "Result: " << num1 << " / " << num2 << " = " << result;
                  std::cout << "\n---\n";
                  }
                  catch(const std::invalid_argument& e){
                  std::cerr << "Error: " << e.what() << "\n";
                  }
                  break;

                default:
                  break;
              }
            
            }while(opt != 5);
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
    
}