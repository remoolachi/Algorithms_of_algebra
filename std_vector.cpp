#include <iostream>
#include <vector>

class Iterator{
public:
    int* current = nullptr;

    using iterator_category = std::random_access_iterator_tag;
    using value_type = int;
    using difference_type = std::ptrdiff_t;
    using pointer = int*;
    using reference = int&;

    Iterator(){ current = nullptr; }
    Iterator(int* arr) : current(arr) {}

    int& operator*() const{
        return *current;
    }
    int* operator->() const{
        return current;
    }

    bool operator==(const Iterator& l2) const{
        return current == l2.current;
    }
    bool operator!=(const Iterator& l2) const{
        return current != l2.current;
    }

    Iterator& operator=(const Iterator& l2){
        current = l2.current; 
        return *this;
    }



    Iterator& operator++(){
        current = current + 1; return *this;}
    Iterator operator++(int){
        Iterator tmp = *this; ++(*this); return tmp;}

    Iterator& operator--(){
        current = current - 1; return *this;}
    Iterator operator--(int) { Iterator tmp = *this; --(*this); return tmp; }

    Iterator operator+(int n) const{
        return Iterator(current + n);}
    Iterator operator-(int n) const{
        return Iterator(current - n); }

    int operator-(const Iterator& l2) const{
        return current - l2.current;}

    bool operator<(const Iterator& l2) const{
        return current < l2.current; }
    bool operator<=(const Iterator& l2) const {
        return current <= l2.current;}
    bool operator>(const Iterator& l2) const {
        return current > l2.current; }
    bool operator>=(const Iterator& l2) const{
        return current >= l2.current;}

    Iterator& operator+=(int n){
        current += n;
        return *this;
    }
    Iterator& operator-=(int n){
        current -= n;
        return *this;
    }

    int& operator[](int n) const{
        return current[n];
    }
};




template <typename Iterator>
void swapp(Iterator a, Iterator b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

template <typename Iterator>
Iterator partition(Iterator l, Iterator r){
    Iterator mid = l + (r-l)/2;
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
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<int> vect;
    vect.reserve(N);
    for (int i = 0; i < N; i++){
        int x;
        std::cin >> x;
        vect.push_back(x);
    }

    if (N > 0){
        Iterator begin_it(vect.data());
        Iterator end_it(vect.data() + N - 1);

        quick_sort(begin_it, end_it);
    }

    for (int i = 0; i < N; i++){
        std::cout << vect[i] << " ";
    }
    return 0;
}