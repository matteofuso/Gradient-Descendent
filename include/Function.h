#ifndef FUNCTION_H
#define FUNCTION_H
#include "Vector2D.h"
#include "Point.h"
#include <string>
#include "exprtk.hpp"

// Abstract Class of a Generic Mathematical Function
class Function
{
public:
    class InvalidExpressionError : public std::runtime_error{
        public:
            InvalidExpressionError(const std::string& message): std::runtime_error(message) {}
    };
    class OutOfBoundsPointError : public std::runtime_error{
        public:
            OutOfBoundsPointError(const std::string& message): std::runtime_error(message) {}
    };
    // Constructor given the function expression
    Function(const std::string& expression);
    // Evaluate and return the function given a point p
    double evaluate(const Point &p) const;
    // Evaluate and return the function partial derivative in x given a point p
    double evaluate_dx(const Point &p) const; // return partial deritive in x
    // Evaluate and return the function partial derivative in y given a point p
    double evaluate_dy(const Point &p) const;
    // Evaluate and return the gradient given a point p
    Vector2D evaluate_gradient(const Point &p) const;
    // Return the string rappresentation of the expression
    const std::string &to_string() const;

private:
    // String that contains the string rappresentation of the expression
    std::string const expr_string;
    //exprtk context variables
    mutable double x = 0.0;
    mutable double y = 0.0;
    exprtk::symbol_table<double> symbol_table;
    exprtk::expression<double> expr;
    //constant used in derivatives
    static constexpr double h = 1e-5;
};

// Operator used to concatenate the Function expression in output streams
std::ostream &operator<<(std::ostream &out, const Function &f);

#endif