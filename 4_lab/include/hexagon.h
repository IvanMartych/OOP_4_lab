#pragma once

#include <iostream>
#include "figure.h"


// класс шестиугольника
template <scalar T>
class Hexagon: public Figure<T>{
    private:
        std::unique_ptr<Point<T>> points[6];

    public:
        Hexagon(){
            for (int i = 0; i < 6; i++){
                points[i] = std::make_unique<Point<T>>();
            }
        } 
        Hexagon(const Point<T> &p1, const Point<T> &p2, const Point<T> &p3, const Point<T> &p4, const Point<T> &p5, const Point<T> &p6){
            points[0] = std::make_unique<Point<T>>(p1);
            points[1] = std::make_unique<Point<T>>(p2);
            points[2] = std::make_unique<Point<T>>(p3);
            points[3] = std::make_unique<Point<T>>(p4);
            points[4] = std::make_unique<Point<T>>(p5);
            points[5] = std::make_unique<Point<T>>(p6);
        } 

        void print(std::ostream& output) const override{
            output << "Hexagon coordinates: ";
                for (int i = 0; i < 6; i++){
                    output << *points[i];
                    if (i == 5){
                        break;
                    }
                    output << " ";
                }
        } 

        void read(std::istream& input) override{
            for (int i = 0; i < 6; i++) {
                points[i] = std::make_unique<Point<T>>();
                input >> *points[i];
            }
        } 
        
        Hexagon& operator=(const Hexagon& other){
            if (this != &other){
                for (int i = 0; i < 6; i++){
                    points[i] = std::make_unique<Point<T>>(*other.points[i]);
                }
            }
            return *this;
        }

        Hexagon& operator=(Hexagon&& other) noexcept{
            if (this != &other){
                for (int i = 0; i < 6; i++){
                    points[i] = std::move(other.points[i]);
                }
            }
            return *this;
        } 

        bool operator==(const Hexagon& other)const  noexcept{
            const Hexagon* other_rhomb = dynamic_cast<const Hexagon*>(&other);
            if (!other_rhomb) {
                return false;
            }
            
            for (int i = 0; i < 6; i++) {
                if (!(points[i]->x == other_rhomb->points[i]->x && points[i]->y == other_rhomb->points[i]->y)) {
                    return false;
                }
            }
            return true;
        }  

        double area_of_figure() const override{
            double side, result;
            side = sqrt(pow(points[0]->x - points[1]->x, 2) + pow(points[0]->y - points[1]->y, 2));
            result = (3 * sqrt(3) * pow(side, 2)) / 2; 
            return result;
        }  
        std::unique_ptr<Point<T>> center_of_figure() const override{
            double x_sum = 0.0, y_sum = 0.0;
            for (int i = 0; i < 6; i++){
                x_sum += points[i]->x;
                y_sum += points[i]->y;
            }
            return std::make_unique<Point<T>>((x_sum)/6, (y_sum)/6);
        }  

        ~Hexagon() override = default;
}; 