// Jacobi.h
#include <iostream>
#include <vector>
#include <cmath>
/** 
 * Класс для решения линейных уравнений методом Якоби
 * Значения записываются через программу
*/
template<class T, bool GaussSeidel = false>
class Jacobi{
public:
    
    Jacobi(std::vector<std::vector<T>>& A, std::vector<T>& b, std::vector<T>& X, int kolStep);
    // достаточное условие сходимости (главнодиагональная превосходимость над строками)
    bool convergenceCondition (std::vector<std::vector<T>>& A);

private:

    void makeStep(std::vector<std::vector<T>>& A, std::vector<T>& b);
    void initValuesX(std::vector<std::vector<T>>& A, std::vector<T>& b, size_t size);
    std::vector<T> X_new;



};

#include "Jacobi.tpp"