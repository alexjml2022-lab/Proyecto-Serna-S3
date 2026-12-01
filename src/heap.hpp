// Archivo con clase genérica de implementación de un heap,
// En vez de usar std::priority_queue, usamos esto porque en el proyecto
// decía que prefería que usáramos estructuras propias en vez de estructuras
// de la librería estándar.

// Autor: José Rodrigo Cisneros Murillo
    
#ifndef IMPLEMENTACION_HEAP_HPP
#define IMPLEMENTACION_HEAP_HPP
#include <vector>
#include <functional>
#include <utility>
#include <cstddef>

template<typename T, typename C = std::greater<T>>
class Heap{
    C Compare{};
    
    std::vector<T> Data{};
    
    void heapify_up(std::size_t i){
	while(i > 0){
	    std::size_t parent{ (i - 1) / 2 };
	    if(Compare(Data[parent], Data[i])) break;
	    std::swap(Data[parent], Data[i]);
	    i = parent;
	}
    }
    
    void heapify_down(std::size_t i){
	std::size_t n{ Data.size() };

	while(true){

	    std::size_t l{ 2 * i + 1 };
	    std::size_t r{ 2 * i + 2 };

	    std::size_t best{ i };

	    if(l < n && Compare(Data[l], Data[best])) best = l;
	    if(r < n && Compare(Data[r], Data[best])) best = r;

	    if(best == i) break;
	    std::swap(Data[i], Data[best]);
	    i = best;
	}
    }
    
public:
    
    Heap(C comp = C{}, std::size_t capacity = 0)
	: Compare(std::move(comp)){
	Data.reserve(capacity);
    }

    bool empty() const {
	return Data.size() == 0;
    }
    
    void push(T t){
	Data.push_back(std::move(t));
	heapify_up(Data.size() - 1);
    }
    
    void pop(){
	if(Data.empty()) return;
	Data[0] = std::move(Data.back());
	Data.pop_back();
	if(!Data.empty()) heapify_down(0);
    }
    
    T top() const {
	return Data.front();
    }
};

#endif
