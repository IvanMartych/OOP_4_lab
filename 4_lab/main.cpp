#include <iostream>
#include <memory>
#include "include/point.h"
#include "include/rhomb.h"
#include "include/pentagon.h"
#include "include/hexagon.h"
#include "include/array_of_figures.h"


// :)
int main() {
    auto rhomb = std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), 
        Point<double>(0, -1), Point<double>(-1, 0)
    );
    auto pentagon = std::make_shared<Pentagon<double>>(
        Point<double>(0, 2), Point<double>(1.9, 0.6),
        Point<double>(1.2, -1.6), Point<double>(-1.2, -1.6), 
        Point<double>(-1.9, 0.6)
    );
    auto hexagon = std::make_shared<Hexagon<double>>(
        Point<double>(2, 0), Point<double>(1, 1.73),
        Point<double>(-1, 1.73), Point<double>(-2, 0),
        Point<double>(-1, -1.73), Point<double>(1, -1.73)
    );

    std::cout << "=== Array_of_figures<Figure<double>> ===" << std::endl;
    Array_of_figures<Figure<double>> arr(3);
    
    arr.add_figure(rhomb);
    arr.add_figure(pentagon);
    arr.add_figure(hexagon);

    std::cout << "Фигур в массиве: " << arr.number_of_figures_value() << std::endl;
    std::cout << "Общая площадь: " << arr.area_sum_of_all_figures() << std::endl;
    std::cout << "Площадь каждой фигуры: " << std::endl;
    arr.area_of_all_figures();
    std::cout << "Геометрический центр каждой из фигур: "<< std::endl;
    arr.center_of_all_figures();

    std::cout << "\n=== Array_of_figures<Rhomb<double>> ===" << std::endl;
    Array_of_figures<Rhomb<double>> rhomb_arr(2);

    rhomb_arr.add_figure(rhomb);
    rhomb_arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 2), Point<double>(2, 0), 
        Point<double>(0, -2), Point<double>(-2, 0)
    ));

    std::cout << "Ромбов в массиве: " << rhomb_arr.number_of_figures_value() << std::endl;

    rhomb_arr.delete_figure_by_index(1);
    std::cout << "Фигур после удаления из массива ромбов: " << rhomb_arr.number_of_figures_value() << std::endl;

    return 0;
}