#pragma once

#include <iostream>
#include "figure.h"
#include <memory>


// класс пятиугольника
template <scalar T>
class Pentagon: public Figure<T>{ 
    private:
        std::unique_ptr<Point<T>> points[5];

    public:
        Pentagon(){
            for (int i = 0; i < 5; i++){
                points[i] = std::make_unique<Point<T>>();
            }
        } 
        Pentagon(const Point<T> &p1, const Point<T> &p2, const Point<T> &p3, const Point<T> &p4, const Point<T> &p5){
            points[0] = std::make_unique<Point<T>>(p1);
            points[1] = std::make_unique<Point<T>>(p2);
            points[2] = std::make_unique<Point<T>>(p3);
            points[3] = std::make_unique<Point<T>>(p4);
            points[4] = std::make_unique<Point<T>>(p5);
        } 

        void print(std::ostream& output) const override{
            output << "Pentagon coordinates: ";
            for (int i = 0; i < 5; i++){
                output << *points[i];
                if (i == 4){
                    break;
                }
                output << " ";
            }
        } 
        void read(std::istream& input) override{
            for (int i = 0; i < 5; i++) {
                points[i] = std::make_unique<Point<T>>();
                input >> *points[i];
            }
        } 
       
        Pentagon& operator=(const Pentagon& other){
            if (this != &other){
                for (int i = 0; i < 5; i++){
                    points[i] = std::make_unique<Point<T>>(*other.points[i]);
                }
            }
            return *this;
        }

        Pentagon& operator=(Pentagon&& other) noexcept{
            if (this != &other){
                for (int i = 0; i < 5; i++){
                    points[i] = std::move(other.points[i]);
                }
            }
            return *this;
        } 

        bool operator==(const Pentagon& other)const  noexcept{
            const Pentagon* other_rhomb = dynamic_cast<const Pentagon*>(&other);
            if (!other_rhomb) {
                return false;
            }
            
            for (int i = 0; i < 5; i++) {
                if (!(points[i]->x == other_rhomb->points[i]->x && points[i]->y == other_rhomb->points[i]->y)) {
                    return false;
                }
            }
            return true;
        } 
        
        double area_of_figure() const override{
            double side, result;
            side = sqrt(pow(points[0]->x - points[1]->x, 2) + pow(points[0]->y - points[1]->y, 2));
            result = 5 * 0.5 * side* (side * sqrt(3)/2);
            return result;
        }

        std::unique_ptr<Point<T>> center_of_figure() const override{
            double x_sum = 0.0, y_sum = 0.0;
            for (int i = 0; i < 5; i++){
                x_sum += points[i]->x;
                y_sum += points[i]->y;
            }
            return std::make_unique<Point<T>>((x_sum)/5, (y_sum)/5);
        } 

        ~Pentagon() override = default; 
}; 

