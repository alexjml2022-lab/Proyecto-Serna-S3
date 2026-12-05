/* Este archivo define constantes usadas en todo el proyecto.
 *
 * Autor: José Rodrigo Cisneros Murillo
 */
#ifndef CONSTANTES_H
#define CONSTANTES_H

namespace constantes{
    [[maybe_unused]] inline constexpr int Tablero_Size{ 3 };
    [[maybe_unused]] inline constexpr int Tablero_Full_Size{ 9 };
    [[maybe_unused]] inline constexpr int Tablero_Posibilidades{ 362'880 };
    [[maybe_unused]] inline constexpr char Archivo_Default[] { "puntajes.txt" };
    [[maybe_unused]] inline constexpr char Nombre_Default[] { "Anonymus" };
};

#endif
