#include <iostream>
#include <vector>
#include "Function.h"
#include "RectangularInterval.h"
#include "GradientDescent.h"
#include "Point.h"
#include "exprtk.hpp"


using namespace GradientDescent;

// data structure used for testing
struct Example
{
    const Function &f;
    RectangularInterval domain;
    Point starting_point;
    double step;
    unsigned int max_iteration;
    double epsilon;
    double expected_min;
};

void print_result(const Example &e, int step_print)
{
    std::cout << "Function: " << e.f << std::endl;
    std::cout << "Final Point - Final Value - Final Gradient Magnitude - Iteration - Status - Error" << std::endl;

    // dividing the output in even sized chunks
    int step = e.max_iteration / step_print;
    int step_remainder = e.max_iteration % step_print;

    // setting up variables for the algorithm
    Point current_point = e.starting_point;
    unsigned int total_iterations = 0; // keeps track of steps done

    for (int i = 0; i < step; i++)
    {
        Result r = gradient_descent(e.f, e.domain, current_point, e.step, e.max_iteration, e.epsilon); // calling the function for each chunk
        // updating the iteractions counter before printing it
        total_iterations += r.iterations;
        r.iterations = total_iterations;
        std::cout << r << " - " << r.final_value - e.expected_min << std::endl;

        current_point = r.final_point; // updates starting point for next cycle

        if (r.status != Status::MaxIterationsReached)
        { // ends function if algorithm converges or diverges
            std::cout << std::endl;
            return;
        }
    }

    if (step_remainder > 0)
    { // printing last chunk if necessary
        Result r = gradient_descent(e.f, e.domain, current_point, e.step, step_remainder, e.epsilon);
        total_iterations += r.iterations;
        r.iterations = total_iterations;
        std::cout << r << " - " << r.final_value - e.expected_min << std::endl
                  << std::endl;
    }

    std::cout << std::endl;
}

int main(int argc, char **argv)
{
    //variable that decides however often many steps results are printed
    const int step_print = 10;
    //input
    std::string expr;
    double x1, x2, y1, y2;
    double x0, y0;
    double step, epsilon;
    unsigned int max_iter;

    std::cout << "Expression f(x, y): ";
    if (!std::getline(std::cin, expr) || expr.empty()) {
        std::cerr << "Error: invalid expression.\n";
        return 1;
    }

    std::cout << "Domain (x1 x2 y1 y2): ";
    if (!(std::cin >> x1 >> x2 >> y1 >> y2)) {
        std::cerr << "Error: invalid domain values.\n";
        return 1;
    }

    std::cout << "Initial point (x0 y0): ";
    if (!(std::cin >> x0 >> y0)) {
        std::cerr << "Error: invalid initial coordinates.\n";
        return 1;
    }

    std::cout << "Step size: ";
    if (!(std::cin >> step)) {
        std::cerr << "Error: invalid step size.\n";
        return 1;
    }

    std::cout << "Maximum iterations: ";
    if (!(std::cin >> max_iter) || max_iter <= 0) {
        std::cerr << "Error: max iterations must be a positive integer.\n";
        return 1;
    }
    max_iter = static_cast<unsigned int>(max_iter);

    std::cout << "Gradient threshold (epsilon): ";
    if (!(std::cin >> epsilon) || epsilon <= 0.0) {
        std::cerr << "Error: epsilon must be positive.\n";
        return 1;
    }


    //TEST
    Function f {expr};

    Example ex {
        f,
        RectangularInterval{x1, x2, y1, y2},
        Point{x0, y0},             
        step,                            
        max_iter,                                 
        epsilon,
        0.0                        
    };

    try
    {
        print_result(ex, step_print);
    }
    catch (const OutOfDomainException &e)
    {
        std::cout << "Starting Point out of domain" << std::endl << std::endl;
    }
    catch (const InvalidStepException &e)
    {
        std::cout << "Step has to be positive" << std::endl << std::endl;
    }
    /*if (argc != 7) {
        std::cerr << "Invalid input, please provide: <expr> <domain> <initial_point> <step> <max_iter> <espilon>";
        return 1;
    }*/


    /*constexpr int step_print = 10;
    // Dataset definition
    F1 f1;
    F2 f2;
    F3 f3;
    F4 f4;
    F5 f5;
    F6 f6;
    F7 f7;
    F8 f8;
    // vector containing all the examples given for the project
    const std::vector<Example> dataset = {
        // Given
        {f1, RectangularInterval{-4.0, 4.0, -4.0, 4.0}, Point{-2.5, 3.5}, 1.0 / 5.0, 100, 0.0},
        {f2, RectangularInterval{-4.0, 4.0, -4.0, 4.0}, Point{-3.2, 2.8}, 2.0 / 25.0, 100, 0.0},
        {f3, RectangularInterval{-1.5, 1.5, -1.5, 1.5}, Point{-1.3, 1.1}, 1.0 / 20.0, 100, 0.0},
        {f4, RectangularInterval{-1.5, 1.5, -1.5, 1.5}, Point{0.2, 1.3}, 1.0 / 20.0, 100, 0.0},
        {f5, RectangularInterval{-2.0, 2.0, -2.0, 2.0}, Point{-1.7, 1.4}, 3.0 / 20.0, 100, 0.0},
        {f6, RectangularInterval{-4.0, 4.0, -4.0, 4.0}, Point{-2.8, -3.1}, 3.0 / 10.0, 100, 0.0},
        {f7, RectangularInterval{-1.5, 1.5, -1.5, 1.5}, Point{-1.1, 0.9}, 1.0 / 5.0, 100, 0.0},
        {f8, RectangularInterval{-4.0, 4.0, -4.0, 4.0}, Point{2.3, -1.7}, 1.0 / 10.0, 100, 0.0},
        // Extra
        {f1, RectangularInterval{-4.0, 4.0, -4.0, 4.0}, Point{-3.5, 2.0}, 0.8, 100, 0.0},
        {f7, RectangularInterval{-1.5, 1.5, -1.5, 1.5}, Point{1.45, -1.45}, 0.2, 200, 0.0},
        {f2, RectangularInterval{-4.0, 4.0, -4.0, 4.0}, Point{1.0, 1.0}, 0.13, 100, 0.0}};
    // testing of the algorithm
    for (Example e : dataset)
    {
        try
        {
            print_result(e, step_print);
        }
        catch (const OutOfDomainException &e)
        {
            std::cout << "Starting Point out of domain" << std::endl << std::endl;
        }
        catch (const InvalidStepException &e)
        {
            std::cout << "Step has to be positive" << std::endl << std::endl;
        }
    }*/

    return 0;
}