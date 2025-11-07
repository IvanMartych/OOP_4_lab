#pragma once

#include <iostream>
#include <istream>
#include <type_traits>
#include <concepts>


template<typename T>
concept scalar = std::is_arithmetic_v<T>; // условие (концепт) на то, что T это скалярный тип данных - int, double и т.д.

// класс Point для координаты точки по осям X и Y
template<scalar T>
class Point{
    public:
        Point(T x, T y){
            this->x = x;
            this->y = y;
        }
        Point(){
            this->x = 0;
            this->y = 0;
        }

        T x; // координата по оси x
        T y; // координата по оси y

        friend std::ostream& operator<<(std::ostream& output, const Point<T> &p){
            output << "[" << p.x << ", " << p.y << "]";
            return output;
        }
        friend std::istream& operator>>(std::istream& input, Point<T> &p){
            input >> p.x >> p.y;
            return input;
        }
};
