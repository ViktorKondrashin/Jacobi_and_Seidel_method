//main.cpp
#include <vector>
#include "Jacobi.h"
#include <clocale>   // для setlocale и LC_ALL


int main(){
    setlocale(LC_ALL, "");
    std::vector<std::vector<double>> matrix_A = {
        {4, 1, 1},
        {1, 3, 1},
        {1, -1, 4}
    };

    std::cout<< R"(Решение СЛАУ методом Якоби и Зейделя
    Заполненная матрица A )" << " " << std::endl;   

    for (unsigned i = 0; i < matrix_A.size(); ++i){
        for (size_t j = 0; j < matrix_A[i].size(); j++)
        {
            std::cout<< matrix_A[i][j] << " ";   
        }
        std::cout<< "" << std::endl;
    }

    std::cout << "Заполненнная матрица b" << std::endl;

    // Записать в виде матрицы строки
    std::vector <double> matrix_b = {6, 5, 4};

    for (size_t i = 0; i < matrix_b.size(); i++)
    {
       std::cout << matrix_b[i] << std::endl;
    }

    // Решение Якоби
    std::vector <double> matrix_x1 = {0, 0, 0}; // в ней ответ
    int kolStep = 1;
    Jacobi<double> jacobi(matrix_A, matrix_b, matrix_x1, kolStep);

    std::cout << "Шаг" << kolStep << ". Решение СЛАУ Якоби: " << std::endl;
    for (size_t i = 0; i < matrix_x1.size(); i++)
    {
       std::cout << "x[" << i << "] = " << matrix_x1[i] << std::endl;
    }

    //Решение Зейделем
    std::vector <double> matrix_x2 = {0, 0, 0}; // в ней ответ
    int kollStep = 1;
    Jacobi<double, true> GaussSeidel(matrix_A, matrix_b, matrix_x2, kollStep);

    std::cout << "Шаг" << kolStep << ". Решение СЛАУ Зейделем: " << std::endl;
    for (size_t i = 0; i < matrix_x2.size(); i++)
    {
       std::cout << "x[" << i << "] = " << matrix_x2[i] << std::endl;
    }

    std::cout <<"Для примера был взят шаг 1. Шаг может быть любым, как и уравнение, записываемое в матрицу A и в матрицу b"
    <<"Матрицы в коде (в main.cpp) матрица а - matrix_A, матрица b - matrix_b, матрица x - matrix_x2. Должен быть математический праильно задан их размер. "
    <<"Пользовательский ввод не реализован. kollstep отвечает за шаг у Зейдуля. kolstep за шаг у Якоби"
    <<"Проверка на сходимость есть. Не реализован случай, если система не сходися, програма завершится"
    <<"Не реализована проверка от дурака (при например если A*b математически не смогут умножится, то будет ошибка)"
    <<"А так решаются любые уравнения с любым шагом";
}