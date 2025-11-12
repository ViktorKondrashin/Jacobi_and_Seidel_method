// Jacobi.tpp

template<class T, bool GaussSeidel>
Jacobi<T, GaussSeidel>::Jacobi(std::vector<std::vector<T>>& A, std::vector<T>& b, std::vector<T>& X, int kolStep){
    convergenceCondition(A);
    initValuesX(A, b, X.size());

    for (int i = 0; i < kolStep; i++) {
        makeStep(A, b);
    }
    X = X_new;
}

template<class T, bool GaussSeidel>
bool Jacobi<T, GaussSeidel>::convergenceCondition (std::vector<std::vector<T>>& A){
    for(size_t i = 0; i < A.size(); ++i){
        T sumRowAbs = 0;
        for (size_t j = 0; j < A[i].size(); ++j){
            sumRowAbs += std::abs(A[i][j]);
        }
        sumRowAbs -= std::abs(A[i][i]);
        if (std::abs(A[i][i]) <= sumRowAbs){
            std::cout<<"Попробуйте поменять местами строки, иначе сходимость не гарантирована" << std::endl;
            return false;
        }
    }
    std::cout<< "Сходимость гараниторованна"<< std::endl;
    return true;
}

template<class T, bool GaussSeidel>
void Jacobi<T, GaussSeidel>::makeStep(std::vector<std::vector<T>>& A, std::vector<T>& b){
    std::vector<T> X_old = X_new;
    for (size_t i = 0; i < A.size(); ++i) {
        T sum = 0;
        for (size_t j = 0; j < A[i].size(); ++j) {
            if (i != j) {
                if (GaussSeidel) {
                    sum += A[i][j] * X_new[j];
                }
                else{
                sum += A[i][j] * X_old[j];
                }
            }
        }
        if(A[i][i] == 0){
            X_new[i] = (b[i] - sum);
        }
        else{
        X_new[i] = (b[i] - sum) / A[i][i];
        }
    }
}

template<class T, bool GaussSeidel>
void Jacobi<T, GaussSeidel>::initValuesX(std::vector<std::vector<T>>& A, std::vector<T>& b, size_t size){
    X_new.resize(size);
    for (size_t i = 0; i < A.size(); i++)
    {
        X_new[i] = b[i] / A[i][i];
        
    }
    
}
