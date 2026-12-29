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