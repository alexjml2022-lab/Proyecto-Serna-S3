// This section defines the main "Game Tree" for the
// A* part of the algorithm to work
// Author: José Rodrigo Cisneros Murillo
#ifndef GAME_TREE_HPP
#define GAME_TREE_HPP

#include "tablero.hpp"
#include "heap.hpp"
#include <algorithm>
#include <cstddef>
#include <unordered_set>
#include <utility>
#include <vector>

// Nodo con pesos para heurística, tablero, e índice del tablero padre
struct Nodo
{
    Tablero t;
    int g;
    int h;
    int padre;
    int f() const { return g + h; }
};

//Functor para comparar la heurística de los tableros
struct Compare
{
    bool operator()(const Nodo& a, const Nodo& b) const {
        if (a.f() != b.f()) return a.f() < b.f();
        return a.g > b.g;
    }
};

//Función hash para guardar tableros ya extendidos en std::unordered_set
struct Hash
{
    std::size_t operator()(const Tablero& t) const {
        std::size_t h{ 0 };
        for (int r{ 0 }; r < constantes::Tablero_Size; ++r)
            for (int c{ 0 }; c < constantes::Tablero_Size; ++c)
                h = h * 9 + t.pos(r, c);
        return h;
    }
};

//Regresa un vector con el camino a tomar para resolverlo, vector vacío si no hay solución
inline std::vector<Tablero> Arbol_conseguir(const Tablero& inicio, const Tablero& fin)
{
    Heap<Nodo, Compare> heap;
    std::unordered_set<Tablero, Hash> visitados;	//Tableros ya visitados
    std::vector<std::pair<Tablero, int>> expandidos;	//Tableros ya expandidos y su padre

    heap.push({inicio, 0, inicio.heuristic(fin), -1});

    while (!heap.empty()) {
        Nodo cur{ heap.top() };
        heap.pop();

        if (!visitados.insert(cur.t).second) continue;

        expandidos.push_back({cur.t, cur.padre});
        int idx = static_cast<int>(expandidos.size()) - 1;

	//Ya llegó a la meta
        if (cur.t == fin) {
            std::vector<Tablero> camino;
            for (int i = idx; i != -1; i = expandidos[i].second){
                camino.push_back(expandidos[i].first);
	    }
            std::reverse(camino.begin(), camino.end());
            return camino;
        }

	//Mete al heap los posibles vecinos
        for (const Tablero& v : cur.t.vecinos()) {
            if (visitados.count(v)) continue;
            heap.push({v, cur.g + 1, v.heuristic(fin), idx});
        }
    }
    return {};
}

#endif
