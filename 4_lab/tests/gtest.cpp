#include <gtest/gtest.h>
#include <sstream>
#include <cmath>
#include <memory>
#include "point.h"
#include "rhomb.h"
#include "pentagon.h"
#include "hexagon.h"
#include "array_of_figures.h"

/* !!!!!!!!!!!!
Особое внимание что в тестах не обязательно присутствуют правильные фигуры (т.е.
очень тяжело задать правильный пятиугольник поэтотому где я просто брал произвольные точки чтобы
проверить что например центр вычисляется корректно)
И также точки фигуры вводятся по порядку по часовой или против часовой
*/

const double EPSILON = 1e-6;

// Тесты для Array_of_figures<Figure<double>> 
TEST(ArrayOfFiguresTest, DefaultConstructorWithBaseType) {
    Array_of_figures<Figure<double>> arr;
    EXPECT_EQ(arr.number_of_figures_value(), 0);
    EXPECT_EQ(arr.capacity_value(), 5);
}

TEST(ArrayOfFiguresTest, ConstructorWithSizeBaseType) {
    Array_of_figures<Figure<double>> arr(3);
    EXPECT_EQ(arr.number_of_figures_value(), 0);
    EXPECT_EQ(arr.capacity_value(), 3);
}

TEST(ArrayOfFiguresTest, ConstructorWithFigureBaseType) {
    auto r = std::make_shared<Rhomb<double>>(Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0));
    Array_of_figures<Figure<double>> arr(r);
    EXPECT_EQ(arr.number_of_figures_value(), 1);
    EXPECT_EQ(arr.capacity_value(), 5);
}

TEST(ArrayOfFiguresTest, AddMultipleFigureTypes) {
    Array_of_figures<Figure<double>> arr;
    
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    ));
    arr.add_figure(std::make_shared<Pentagon<double>>(
        Point<double>(1, 1), Point<double>(2, 2), Point<double>(3, 3), Point<double>(4, 4), Point<double>(5, 5)
    ));
    arr.add_figure(std::make_shared<Hexagon<double>>(
        Point<double>(1, 1), Point<double>(2, 2), Point<double>(3, 3), Point<double>(4, 4), Point<double>(5, 5), Point<double>(6, 6)
    ));
    
    EXPECT_EQ(arr.number_of_figures_value(), 3);
}

TEST(ArrayOfFiguresTest, AreaSumWithMixedFigures) {
    Array_of_figures<Figure<double>> arr;
    
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    )); // area ≈ 2.0
    
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 2), Point<double>(2, 0), Point<double>(0, -2), Point<double>(-2, 0)
    )); // area ≈ 8.0
    
    double total_area = arr.area_sum_of_all_figures();
    EXPECT_NEAR(total_area, 10.0, EPSILON);
}

TEST(ArrayOfFiguresTest, DeleteFigureByIndexBaseType) {
    Array_of_figures<Figure<double>> arr;
    
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    ));
    arr.add_figure(std::make_shared<Pentagon<double>>(
        Point<double>(1, 1), Point<double>(2, 2), Point<double>(3, 3), Point<double>(4, 4), Point<double>(5, 5)
    ));
    
    EXPECT_TRUE(arr.delete_figure_by_index(0));
    EXPECT_EQ(arr.number_of_figures_value(), 1);
}

// Тесты для Array_of_figures<Rhomb<double>> 
TEST(ArrayOfFiguresTest, RhombSpecificArray) {
    Array_of_figures<Rhomb<double>> arr(5);
    
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    ));
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 2), Point<double>(2, 0), Point<double>(0, -2), Point<double>(-2, 0)
    ));
    
    EXPECT_EQ(arr.number_of_figures_value(), 2);
    EXPECT_EQ(arr.capacity_value(), 5);
    
    // Проверяем доступ по индексу
    auto rhomb = arr[0];
    EXPECT_NE(rhomb, nullptr);
    EXPECT_NEAR(rhomb->area_of_figure(), 2.0, EPSILON);
}

TEST(ArrayOfFiguresTest, PentagonSpecificArray) {
    Array_of_figures<Pentagon<double>> arr(2);
    
    arr.add_figure(std::make_shared<Pentagon<double>>(
        Point<double>(1, 1), Point<double>(2, 2), Point<double>(3, 3), Point<double>(4, 4), Point<double>(5, 5)
    ));
    
    EXPECT_EQ(arr.number_of_figures_value(), 1);
    EXPECT_EQ(arr.capacity_value(), 2);
}

TEST(ArrayOfFiguresTest, HexagonSpecificArray) {
    Array_of_figures<Hexagon<double>> arr(3);
    
    arr.add_figure(std::make_shared<Hexagon<double>>(
        Point<double>(1, 1), Point<double>(2, 2), Point<double>(3, 3), 
        Point<double>(4, 4), Point<double>(5, 5), Point<double>(6, 6)
    ));
    
    EXPECT_EQ(arr.number_of_figures_value(), 1);
    EXPECT_EQ(arr.capacity_value(), 3);
}

// Тесты с типом float для разных фигур
TEST(ArrayOfFiguresTest, FloatTypeRhombAndPentagon) {
    Array_of_figures<Figure<float>> arr;
    
    // Ромб с float координатами
    arr.add_figure(std::make_shared<Rhomb<float>>(
        Point<float>(0.5f, 1.5f), Point<float>(1.5f, 0.5f), 
        Point<float>(0.5f, -0.5f), Point<float>(-0.5f, 0.5f)
    ));
    
    // Пятиугольник с float координатами
    arr.add_figure(std::make_shared<Pentagon<float>>(
        Point<float>(1.1f, 1.2f), Point<float>(2.3f, 2.4f), 
        Point<float>(3.5f, 3.6f), Point<float>(4.7f, 4.8f), 
        Point<float>(5.9f, 6.0f)
    ));
    
    EXPECT_EQ(arr.number_of_figures_value(), 2);
    
    // Проверяем вычисление центра для ромба
    auto center = arr[0]->center_of_figure();
    EXPECT_NEAR(center->x, 0.5f, EPSILON);
    EXPECT_NEAR(center->y, 0.5f, EPSILON);
}

// Тесты с типом int для разных фигур
TEST(ArrayOfFiguresTest, IntTypeRhombAndHexagon) {
    Array_of_figures<Figure<int>> arr;
    
    // Ромб с int координатами
    arr.add_figure(std::make_shared<Rhomb<int>>(
        Point<int>(0, 2), Point<int>(2, 0), 
        Point<int>(0, -2), Point<int>(-2, 0)
    ));
    
    // Шестиугольник с int координатами
    arr.add_figure(std::make_shared<Hexagon<int>>(
        Point<int>(1, 1), Point<int>(2, 2), Point<int>(3, 3),
        Point<int>(4, 4), Point<int>(5, 5), Point<int>(6, 6)
    ));
    
    EXPECT_EQ(arr.number_of_figures_value(), 2);
    
    // Проверяем вычисление центра для ромба
    auto center = arr[0]->center_of_figure();
    EXPECT_EQ(center->x, 0);
    EXPECT_EQ(center->y, 0);
}

// Тесты с типом float для конкретных массивов
TEST(ArrayOfFiguresTest, FloatSpecificArrays) {
    // Массив ромбов с float
    Array_of_figures<Rhomb<float>> rhomb_arr(3);
    rhomb_arr.add_figure(std::make_shared<Rhomb<float>>(
        Point<float>(1.0f, 2.0f), Point<float>(2.0f, 1.0f),
        Point<float>(1.0f, 0.0f), Point<float>(0.0f, 1.0f)
    ));
    
    // Массив пятиугольников с float
    Array_of_figures<Pentagon<float>> pentagon_arr(2);
    pentagon_arr.add_figure(std::make_shared<Pentagon<float>>(
        Point<float>(0.5f, 1.5f), Point<float>(1.5f, 2.5f),
        Point<float>(2.5f, 1.5f), Point<float>(2.0f, 0.5f),
        Point<float>(1.0f, 0.5f)
    ));
    
    EXPECT_EQ(rhomb_arr.number_of_figures_value(), 1);
    EXPECT_EQ(pentagon_arr.number_of_figures_value(), 1);
}

// Тесты с типом int для конкретных массивов
TEST(ArrayOfFiguresTest, IntSpecificArrays) {
    // Массив шестиугольников с int
    Array_of_figures<Hexagon<int>> hexagon_arr(4);
    hexagon_arr.add_figure(std::make_shared<Hexagon<int>>(
        Point<int>(0, 1), Point<int>(1, 2), Point<int>(2, 1),
        Point<int>(2, 0), Point<int>(1, -1), Point<int>(0, 0)
    ));
    
    // Массив ромбов с int
    Array_of_figures<Rhomb<int>> rhomb_arr(2);
    rhomb_arr.add_figure(std::make_shared<Rhomb<int>>(
        Point<int>(-1, 0), Point<int>(0, 1), 
        Point<int>(1, 0), Point<int>(0, -1)
    ));
    
    EXPECT_EQ(hexagon_arr.number_of_figures_value(), 1);
    EXPECT_EQ(rhomb_arr.number_of_figures_value(), 1);
    
    // Проверяем площадь для ромба с int координатами
    auto rhomb = rhomb_arr[0];
    EXPECT_NEAR(rhomb->area_of_figure(), 2.0, EPSILON);
}

// Тесты для проверки площадей с разными скалярными типами
TEST(FigureAreaTest, AreaWithDifferentScalarTypes) {
    // Double тип
    auto rhomb_double = std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0),
        Point<double>(0, -1), Point<double>(-1, 0)
    );
    EXPECT_NEAR(rhomb_double->area_of_figure(), 2.0, EPSILON);
    
    // Float тип
    auto rhomb_float = std::make_shared<Rhomb<float>>(
        Point<float>(0.0f, 1.0f), Point<float>(1.0f, 0.0f),
        Point<float>(0.0f, -1.0f), Point<float>(-1.0f, 0.0f)
    );
    EXPECT_NEAR(rhomb_float->area_of_figure(), 2.0f, EPSILON);
    
    // Int тип
    auto rhomb_int = std::make_shared<Rhomb<int>>(
        Point<int>(0, 2), Point<int>(2, 0),
        Point<int>(0, -2), Point<int>(-2, 0)
    );
    EXPECT_NEAR(rhomb_int->area_of_figure(), 8.0, EPSILON);
}

// Смешанные тесты с разными типами в одном тесте
TEST(ArrayOfFiguresTest, MixedScalarTypesComparison) {
    // Double массив
    Array_of_figures<Figure<double>> double_arr;
    double_arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0.0, 1.0), Point<double>(1.0, 0.0),
        Point<double>(0.0, -1.0), Point<double>(-1.0, 0.0)
    ));
    
    // Float массив
    Array_of_figures<Figure<float>> float_arr;
    float_arr.add_figure(std::make_shared<Rhomb<float>>(
        Point<float>(0.0f, 1.0f), Point<float>(1.0f, 0.0f),
        Point<float>(0.0f, -1.0f), Point<float>(-1.0f, 0.0f)
    ));
    
    // Int массив
    Array_of_figures<Figure<int>> int_arr;
    int_arr.add_figure(std::make_shared<Rhomb<int>>(
        Point<int>(0, 2), Point<int>(2, 0),
        Point<int>(0, -2), Point<int>(-2, 0)
    ));
    
    EXPECT_EQ(double_arr.number_of_figures_value(), 1);
    EXPECT_EQ(float_arr.number_of_figures_value(), 1);
    EXPECT_EQ(int_arr.number_of_figures_value(), 1);
    
    // Проверяем что площади вычисляются для всех типов
    EXPECT_GT(double_arr.area_sum_of_all_figures(), 0);
    EXPECT_GT(float_arr.area_sum_of_all_figures(), 0);
    EXPECT_GT(int_arr.area_sum_of_all_figures(), 0);
}

// Тесты с удалением для разных типов
TEST(ArrayOfFiguresTest, DeleteFigureDifferentTypes) {
    // Float массив
    Array_of_figures<Figure<float>> float_arr;
    float_arr.add_figure(std::make_shared<Rhomb<float>>(
        Point<float>(0.1f, 0.2f), Point<float>(0.3f, 0.4f),
        Point<float>(0.5f, 0.6f), Point<float>(0.7f, 0.8f)
    ));
    
    EXPECT_TRUE(float_arr.delete_figure_by_index(0));
    EXPECT_EQ(float_arr.number_of_figures_value(), 0);
    
    // Int массив
    Array_of_figures<Figure<int>> int_arr;
    int_arr.add_figure(std::make_shared<Pentagon<int>>(
        Point<int>(1, 2), Point<int>(3, 4), Point<int>(5, 6),
        Point<int>(7, 8), Point<int>(9, 10)
    ));
    
    EXPECT_TRUE(int_arr.delete_figure_by_index(0));
    EXPECT_EQ(int_arr.number_of_figures_value(), 0);
}

TEST(ArrayOfFiguresTest, SubscriptOperator) {
    Array_of_figures<Figure<double>> arr;
    
    auto rhomb = std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    );
    arr.add_figure(rhomb);
    
    auto fig = arr[0];
    EXPECT_NE(fig, nullptr);
    auto center = fig->center_of_figure();
    EXPECT_NEAR(center->x, 0.0, EPSILON);
    EXPECT_NEAR(center->y, 0.0, EPSILON);
}

TEST(ArrayOfFiguresTest, SubscriptOperatorInvalidIndex) {
    Array_of_figures<Figure<double>> arr;
    
    arr.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    ));
    
    auto fig = arr[10]; 
    EXPECT_EQ(fig, nullptr);
}

TEST(ArrayOfFiguresTest, AreaSumOfEmptyArray) {
    Array_of_figures<Figure<double>> arr;
    double total_area = arr.area_sum_of_all_figures();
    EXPECT_DOUBLE_EQ(total_area, 0.0);
}

TEST(ArrayOfFiguresTest, ResizeCapacity) {
    Array_of_figures<Figure<double>> arr(2); 
    
    for (int i = 0; i < 5; i++) {
        arr.add_figure(std::make_shared<Rhomb<double>>(
            Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
        ));
    }
    
    EXPECT_EQ(arr.number_of_figures_value(), 5);
    EXPECT_GE(arr.capacity_value(), 5); // Емкость должна увеличиться
}

// Демонстрация требования: работа с базовым типом и типами-наследниками
TEST(RequirementTest, BaseTypeAndDerivedTypes) {
    // Базовый тип Figure*
    Array_of_figures<Figure<double>> base_array(3);
    
    // Типы-наследники
    Array_of_figures<Rhomb<double>> rhomb_array(5);
    Array_of_figures<Pentagon<double>> pentagon_array(2);
    Array_of_figures<Hexagon<double>> hexagon_array(4);
    
    // Добавляем фигуры в базовый массив
    base_array.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 1), Point<double>(1, 0), Point<double>(0, -1), Point<double>(-1, 0)
    ));
    base_array.add_figure(std::make_shared<Pentagon<double>>(
        Point<double>(1, 1), Point<double>(2, 2), Point<double>(3, 3), Point<double>(4, 4), Point<double>(5, 5)
    ));
    
    // Добавляем фигуры в массивы конкретных типов
    rhomb_array.add_figure(std::make_shared<Rhomb<double>>(
        Point<double>(0, 2), Point<double>(2, 0), Point<double>(0, -2), Point<double>(-2, 0)
    ));
    
    pentagon_array.add_figure(std::make_shared<Pentagon<double>>(
        Point<double>(0, 2), Point<double>(1.9, 0.6), Point<double>(1.2, -1.6), 
        Point<double>(-1.2, -1.6), Point<double>(-1.9, 0.6)
    ));
    
    EXPECT_EQ(base_array.number_of_figures_value(), 2);
    EXPECT_EQ(rhomb_array.number_of_figures_value(), 1);
    EXPECT_EQ(pentagon_array.number_of_figures_value(), 1);
    EXPECT_EQ(hexagon_array.number_of_figures_value(), 0);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}