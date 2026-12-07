// Домашнее задание №3(задание №1).cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <future>       
#include <thread>      
#include <iostream>     
#include <stdexcept>   
#include <exception>    
#include <utility>  
#include <stdexcept>



template <class T>
void Sorting_selection(T* arr, int size)
{
	for (int i = 0; i < size - 1; i++)
	{
		std::promise<int> prom;
		std::future<int>  fut = prom.get_future();

		std::thread worker(
			[arr, i, size, p = std::move(prom)]() mutable
			{
				try {
					int min_index = i;
					for (int j = i + 1; j < size; j++)
						if (arr[j] < arr[min_index])
							min_index = j;
					p.set_value(min_index);
				}
				catch (...) {
					p.set_exception(std::current_exception());
				}
			}
		);

		int min_index = fut.get();   
		worker.join();

		if (min_index != i)
		{
			T temp = arr[i];
			arr[i] = arr[min_index];
			arr[min_index] = temp;
		}
	}
}

int main()
{
	int size;
	std::cout << "Enter array size: ";
	std::cin >> size;


	int* arr = new int[size];
	std::cout << "Enter " << size << " elements: ";
	for (int i = 0; i < size; i++)
	{
		std::cin >> arr[i];
	}
		

	Sorting_selection<int>(arr, size);

	std::cout << "Sorted: ";
	for (int i = 0; i < size; i++)
	{
		std::cout << arr[i] << " ";
	}
		
	std::cout << std::endl;

	delete[] arr;
}
