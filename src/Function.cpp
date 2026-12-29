#include "Function.h"
#include "Point.h"
#include "Vector2D.h"
#include <iostream>
#include <string>

//constructor of function that takes in input a string with the reprensation of the function and initializes x,y
Function::Function(const std::string& expression) : expr_string{expression}, x(0.0), y(0.0) {

    //preparation for symbol table f(x,y)
    symbol_table.add_variable("x", x);
    symbol_table.add_variable("y", y);
    symbol_table.add_constants();
    //attaching symbol table to the expression
    expr.register_symbol_table(symbol_table);

    //parsing
    exprtk::parser<double> parser;
    if (!parser.compile(expression, expr)) {
        throw InvalidExpressionError("Invalid expression " + expression + ": " + parser.error());
    }
}

double Function::evaluate(const Point &p) const{
    x = p.getX();
    y = p.getY();
    double result = expr.value();
    if (!std::isfinite(result)) {
        throw OutOfBoundsPointError("Function value is undefined on this point");
    }
    return result;
}

double Function::evaluate_dx(const Point& p) const
{
    double f_plus  = evaluate(Point{p.getX() + h, p.getY()});
    double f_minus = evaluate(Point{p.getX() - h, p.getY()});
    return (f_plus - f_minus) / (2.0 * h);
}

double Function::evaluate_dy(const Point& p) const
{
    double f_plus  = evaluate(Point{p.getX(), p.getY() + h});
    double f_minus = evaluate(Point{p.getX(), p.getY() - h});
    return (f_plus - f_minus) / (2.0 * h);
}

//evaluate_gradient(const Point&) is defined here so that all other classes can inherit the same behavior, as is the definition of the gradient
Vector2D Function::evaluate_gradient(const Point &p) const
{
    return Vector2D(evaluate_dx(p), evaluate_dy(p));
}

//method to get the reprensation of the function for output purposes
const std::string &Function::to_string() const
{
    return expr_string;
}

//operator to make the output easier
std::ostream &operator<<(std::ostream &out, const Function &f)
{
    return out << f.to_string();
}