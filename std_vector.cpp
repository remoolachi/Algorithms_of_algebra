#include <iostream>
#include <vector>

template <typename Iterator>
void swapp(Iterator a, Iterator b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

template <typename Iterator>
Iterator partition(Iterator l, Iterator r){
    Iterator mid = l+(r-l) / 2;
    int V = *mid;
    Iterator i = l;
    Iterator j = r;
    bool flag = false;

    while (i <= j && !flag){
        while (*i < V){
            ++i;
        }
        while (*j > V){
            --j;
        }
        if (i >= j){
            flag = true;
        }
        else{
            swapp(i, j);
            ++i;
            --j;
        }
    }
    return j;
}

template <typename Iterator>
void quick_sort(Iterator l, Iterator r){
    if (l<r){
        Iterator q = partition(l, r);
        quick_sort(l, q);
        quick_sort(q+1, r);
    }
}


int main(){
    int N;
    std::cin >> N;

    std::vector<int> vect;
    vect.reserve(N);
    for (int i = 0; i < N; i++){
        int x;
        std::cin >> x;
        vect.push_back(x);
    }

    quick_sort(vect.begin(), vect.end() - 1);

    for (int i = 0; i < N; i++){
        std::cout << vect[i] << " ";
    }
    return 0;
}