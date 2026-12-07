// Домашнее задание №3(задание №2).cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <future>       
#include <thread>      
#include <iostream>     
#include <stdexcept>   
#include <exception>    
#include <utility>  
#include <stdexcept>
#include <iterator>
#include <algorithm>
#include <vector>

template<class T>
void fillVector(std::vector<T>* vec, int size_vec)
{
	while (static_cast<int>(vec->size()) < size_vec)
	{
		T a;
		std::cin >> a;
		vec->push_back(a);
	}
}


template<class T>
void doubleElement(T& x)
{
	x *= 2;
}

template<class It, class Func>
void parallel_for_each(It it_begin, It it_end, Func& func)
{
    auto n = std::distance(it_begin, it_end);
    if (n == 0) return;

   
    if (n <= 1000)
    {
        for (auto it = it_begin; it != it_end; ++it)
            func(*it);
        return;
    }

  
    auto mid = it_begin + n / 2;

    
    auto fut = std::async(std::launch::async,
        [it_begin, mid, &func]() mutable {
            parallel_for_each(it_begin, mid, func);
        });

    parallel_for_each(mid, it_end, func);

    fut.get();   
}
int main()
{
    int size;
    std::cout << "Enter size: ";
    std::cin >> size;
    if (size <= 0) return 1;

    std::vector<int> vec;
    vec.reserve(size);

    
    fillVector(&vec, size);

   
    parallel_for_each(vec.begin(), vec.end(), doubleElement<int>);

    
    std::cout << "Result: ";
    for (int x : vec) std::cout << x << " ";
    std::cout << std::endl;
}


