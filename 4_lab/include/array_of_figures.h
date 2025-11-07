#pragma once

#include "figure.h"
#include "rhomb.h"
#include "pentagon.h"
#include "hexagon.h"
#include "point.h"
#include <cstddef>
#include <iostream>
#include <memory>


// класс Array_of_figures представляет из себя реализацию массива для хранения фигур (в массиве хранятся указатели на фигуры)
template<class FigureType>
class Array_of_figures{
    private:
        size_t number_of_figures; // количество фигур в массиве
        size_t array_capacity; // вместимость массива, по умолчанию вместимость равна пяти эментам 
        std::shared_ptr<std::shared_ptr<FigureType>[]> figures{nullptr};  
        // дополнительный метод для увеличения вместимости массива
        void resize_capacity(){
            size_t new_capacity = (this->array_capacity) * 2;
            auto new_figures = std::make_shared<std::shared_ptr<FigureType>[]>(new_capacity);

            for (size_t i = 0; i < array_capacity; i++){
                new_figures[i] = std::move(figures[i]); 
            }
            for (size_t j = array_capacity; j < new_capacity; j++){
                new_figures[j] = nullptr; 
            }
            
            figures = std::move(new_figures);
            array_capacity = new_capacity;
        } 

    public:
        Array_of_figures(){
            this->array_capacity = 5;
            this->number_of_figures = 0;
            figures = std::make_shared<std::shared_ptr<FigureType>[]>(array_capacity);
            for (size_t i = 0; i < array_capacity; i++){
                figures[i] = nullptr;
            }
        
        } 
        Array_of_figures(const std::shared_ptr<FigureType>& figure){
            this->array_capacity = 5;
            this->number_of_figures = 1;
            figures = std::make_shared<std::shared_ptr<FigureType>[]>(array_capacity);
            for (size_t i = 0; i < array_capacity; i++){
                if (i == 0){
                    figures[i] = figure;
                } else {
                    figures[i] = nullptr;
                }   
            }
        }
        Array_of_figures(size_t len){
            this->number_of_figures = 0;
            this->array_capacity = len;
            figures = std::make_shared<std::shared_ptr<FigureType>[]>(array_capacity);
            for (size_t i = 0; i < len; i++){
                figures[i] = nullptr;
            }
        }
        // добавления фигуры в массив
        void add_figure(const std::shared_ptr<FigureType>& figure){
            if (figures[array_capacity - 1] != nullptr){
                resize_capacity();
            }

            figures[number_of_figures] = figure;
            number_of_figures++;
        } 
        
        // нахождение всех площадей фигур по отдельности
        void area_of_all_figures() const{
            for (int i = 0; i < number_of_figures; i++){
                std::cout << "Area: " << figures[i]->area_of_figure() << std::endl;
            }
        }

        // нахождение всех центров фигур 
        void center_of_all_figures() const{
            for (int i = 0; i < number_of_figures; i++){
                const char* figure = "";
                std::cout << "Center: " << *(figures[i]->center_of_figure()) << std::endl;
            }
        }
        
        // общая сумма площадей фигур в массиве 
        double area_sum_of_all_figures()const{
            double area_sum = 0.0;
            for (int i = 0; i < (number_of_figures); i++){
                area_sum += figures[i]->area_of_figure();
            }
            return area_sum;
        } 

        // удаления фигуры из массива по индексу
        bool delete_figure_by_index(size_t index){
            if (index >= number_of_figures){
                return false;
            }
            figures[index].reset();
            
            for (size_t i = index; i < number_of_figures - 1; i++){
                figures[i] = figures[i+1];
            }
            
            figures[number_of_figures-1] = nullptr;
            number_of_figures--;
            
            return true;
        } 

        std::shared_ptr<FigureType> operator[](size_t index){
            if (index > (number_of_figures - 1)){
                return nullptr;
            }
            return figures[index];
        } 

        // сеттер для получения количества фигур в массиве
        size_t number_of_figures_value() const{
            return this->number_of_figures;
        }
        // сеттер для получения значения вместимости массива 
        size_t capacity_value() const{
            return this->array_capacity;
        } 

         ~Array_of_figures() = default; 
};
