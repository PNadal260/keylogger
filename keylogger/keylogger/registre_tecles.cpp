#include <iostream>   // Entrada i sortida per consola
#include <fstream>    // Gestió de fitxers
#include <chrono>     // Temps i timestamps
#include <conio.h>    // Captura de tecles en Windows (només amb focus)

/*
 * Funció que retorna el timestamp actual en mil·lisegons
 * des de l'època Unix (01/01/1970).
 * S'utilitza per registrar el moment exacte de cada esdeveniment.
 */
long long timestamp_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

int main() {

    // Missatge inicial informant del comportament de l'aplicació
    std::cout << "Aplicacio de prova: registra tecles dins del terminal (amb focus).\n";
    std::cout << "NO es fa captura global del sistema.\n\n";

    // Confirmació explícita de l'usuari abans de començar
    std::string confirmacio;
    std::cout << "Escriviu SI per comencar: ";
    std::cin >> confirmacio;

    // Si l'usuari no confirma, el programa finalitza
    if (confirmacio != "SI") {
        std::cout << "Confirmacio incorrecta. Sortint...\n";
        return 0;
    }

    // Creació del fitxer de registre en format CSV
    std::ofstream log("registre.csv");
    if (!log.is_open()) {
        std::cerr << "Error obrint el fitxer de registre.\n";
        return 1;
    }

    // Capçalera del fitxer CSV
    log << "seq,timestamp,key\n";

    // Informació de funcionament per a l'usuari
    std::cout << "\nMode interactiu activat.\n";
    std::cout << "Prem ESC per sortir.\n\n";

    int seq = 1; // Comptador de seqüència d'esdeveniments

    // Bucle principal del programa
    while (true) {

        // _kbhit comprova si hi ha una tecla premuda (sense bloquejar)
        if (_kbhit()) {

            // _getch llegeix la tecla sense esperar ENTER ni mostrar-la
            int tecla = _getch();

            // Obtenim el timestamp en el moment de la pulsació
            long long ts = timestamp_ms();

            // Si la tecla és ESC (codi ASCII 27), sortim del programa
            if (tecla == 27) {
                std::cout << "ESC detectat. Sortint...\n";
                log << seq++ << "," << ts << ",ESC\n";
                break;
            }

            // Mostrem l'esdeveniment per pantalla
            std::cout << "[" << seq << "] timestamp=" << ts
                << " tecla=" << (char)tecla << "\n";

            // Guardem l'esdeveniment al fitxer de registre
            log << seq++ << "," << ts << "," << (char)tecla << "\n";
        }
    }

    // Tancament del fitxer de registre
    log.close();

    std::cout << "Registre guardat a registre.csv\n";
    return 0;
}