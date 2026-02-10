#include <iostream>
#include <string>
#include <vector>
#include <fstream>

char rotor1[26], rotor2[26], rotor3[26];   //rotores
char notch1 = 'Z', notch2 = 'Z', notch3 = 'Z';  // Posiciones de notch

//MENU
void menu() {
    std::cout << "\n======== ENIGMA ========" << std::endl;
    std::cout << "1. Cifrar Mensaje" << std::endl;
    std::cout << "2. Descifrar Mensaje" << std::endl;
    std::cout << "3. Editar Rotores" << std::endl;
    std::cout << "4. Salir" << std::endl;
}

//cargar rotores
bool cargarRotor(const char nombreFichero[], char rotor[26], char notches[3]) {
    std::ifstream f(nombreFichero);  // Abrir archivo de rotor

    // Verificar si se a abierto el archivo bien
    if (!f.is_open()) {
        std::cout << "[ERROR] No se pudo abrir " << nombreFichero << std::endl;
        notches[0] = 'Z';  // Valor por defecto si falla
        return false;
    }

    // Leer el cableado
    for (int i = 0; i < 26; i++) {
        f >> rotor[i];  //Leer cada letra
    }

    // Leer la letra de notch
    if (!(f >> notches[0])) {
        notches[0] = 'Z';  //Sino hay notch usa Z
    }

    // Validar 26 letras únicas A-Z
    bool letras[26] = { false };  // Array para marcar letras vistas
    for (int i = 0; i < 26; i++) {
        // Comprobar que es letra A-Z y no repetida
        if (rotor[i] < 'A' || rotor[i] > 'Z' || letras[rotor[i] - 'A']) {
            std::cout << "[ERROR] " << nombreFichero << ": permutación incorrecta" << std::endl;
            f.close();
            return false;
        }
        letras[rotor[i] - 'A'] = true;  // Marcar letra como vista
    }

    f.close();
    return true;
}



int main()
{
    std::cout << "Cargando rotores..." << std::endl;

    // Cargar rotor 1
    char notches1[3] = { 'Z','Z','Z' };
    if (!cargarRotor("Rotor1.txt", rotor1, notches1)) return 1;
    notch1 = notches1[0];

    // Cargar rotor 2  
    char notches2[3] = { 'Z','Z','Z' };
    if (!cargarRotor("Rotor2.txt", rotor2, notches2)) return 1;
    notch2 = notches2[0];

    // Cargar rotor 3
    char notches3[3] = { 'Z','Z','Z' };
    if (!cargarRotor("Rotor3.txt", rotor3, notches3)) return 1;
    notch3 = notches3[0];

    std::cout << "Notches: R1=" << notch1 << " R2=" << notch2 << " R3=" << notch3 << std::endl;


    int opcion = 0;
    while (opcion != 4)
    {
        menu();
        std::cin >> opcion;
        switch (opcion)
        {
        case 1:
            std::cout << "Cifrando..." << std::endl;
            break;
        case 2:
            std::cout << "Descifrando..." << std::endl;
            break;
        case 3:
            std::cout << "Edita los rotores" << std::endl;
            break;
        case 4:
            std::cout << "Saliendo..." << std::endl;
            break;
        default:
            break;
        }
    }
    return 0;
}
