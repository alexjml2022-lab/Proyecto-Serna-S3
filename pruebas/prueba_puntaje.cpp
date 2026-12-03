#include "../src/puntaje.hpp"

int main()
{
    Puntaje *p;
    PuntajeJugador pPlayer(67, "Rodrigazo");
    PuntajeMaquina pMaquina(676767);

    p = &pPlayer;
    std::cout << "Puntaje " << pPlayer.obtenerNombre() << p->obtenerPuntaje() << "\n";
    p->guardarPuntaje();

    p = &pMaquina;
    std::cout << "Puntaje máquina: " << p->obtenerPuntaje() << "\n";
    p->guardarPuntaje();
}
