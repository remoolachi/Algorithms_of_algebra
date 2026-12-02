#include <iostream>
#include <algorithm>
#include <cstddef>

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

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    
    int* arr = new int[N];
    

    for (int i = 0; i < N; i++){
        std::cin >> arr[i];
    }


    std::sort(Iterator(arr), Iterator(arr+N));

    for (int i = 0; i < N; i++){
        if (i) std::cout << " ";
        std::cout << arr[i];
    }

    return 0;
}