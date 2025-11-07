#pragma once

#include <iostream>
#include <ostream>
#include "figure.h"
#include <memory>

/*
Для других фигур, методы имеют аналогичные названия, что и в этом классе ромба, поэтому только в 
классе ромба подписал комментариями, что делают определённые методы!!!
*/


// класс ромба
template <scalar T>
class Rhomb: public Figure<T>{
    private:
        std::unique_ptr<Point<T>> points[4];

    public:
        // конструктоор по умолчанию
        Rhomb(){
            for (int i = 0; i < 4; i++){
                points[i] = std::make_unique<Point<T>>();
            }
        }
        // конструктор по точка (четыре точки)
        Rhomb(const Point<T> &p1, const Point<T> &p2, const Point<T> &p3, const Point<T> &p4){
            points[0] = std::make_unique<Point<T>>(p1);
            points[1] = std::make_unique<Point<T>>(p2);
            points[2] = std::make_unique<Point<T>>(p3);
            points[3] = std::make_unique<Point<T>>(p4);
        }   
        // печать ромба
        void print(std::ostream& output) const override{
            output << "Rhomb coordinates: ";
            for (int i = 0; i < 4; i++){
                output << *points[i];
                if (i == 3){
                    break;
                }
                output << " ";
            }
        } 
        // чтение ромба
        void read(std::istream& input) override{
            for (int i = 0; i < 4; i++) {
                points[i] = std::make_unique<Point<T>>();
                input >> *points[i];
            }
        } 
        // перегрузка оператора копирования 
        Rhomb& operator=(const Rhomb& other){
            if (this != &other){
            for (int i = 0; i < 4; i++){
                points[i] = std::make_unique<Point<T>>(*other.points[i]);
                }
            }
            return *this;
        }
        // перегрузка опреатора перемещения
        Rhomb& operator=(Rhomb&& other) noexcept{
            if (this != &other){
                for (int i = 0; i < 4; i++){
                    points[i] = std::move(other.points[i]);
                }
            }
            return *this;
        } 
        // перегрузка оператора сравнения
        bool operator==(const Rhomb& other)const noexcept{
            const Rhomb* other_rhomb = dynamic_cast<const Rhomb*>(&other);
            if (!other_rhomb) {
                return false;
            }
            
            for (int i = 0; i < 4; i++) {
                if (!(points[i]->x == other_rhomb->points[i]->x && points[i]->y == other_rhomb->points[i]->y)) {
                    return false;
                }
            }
            return true;
        } 
        // площадь ромба
        double area_of_figure() const override{
            double diag1, diag2, result_area;
            diag1 = sqrt(pow(points[0]->x - points[2]->x, 2) + pow(points[0]->y - points[2]->y, 2));
            diag2 = sqrt(pow(points[1]->x - points[3]->x, 2) + pow(points[1]->y - points[3]->y, 2));
            result_area = 0.5 * diag1 * diag2;
            return result_area;
        }
        // центр ромба
        std::unique_ptr<Point<T>> center_of_figure() const override{
            return std::make_unique<Point<T>>((points[0]->x + points[2]->x)/2, (points[0]->y + points[2]->y)/2);
        }

        ~Rhomb() override = default; 
}; 

