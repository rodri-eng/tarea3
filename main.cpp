#include <iostream>
#include <string>
#include <list>
#include <functional>
#include "Entity.h"
#include "CommandCenter.h"

using namespace std;

void comandoMoverLibre(Entity& entidad, const list<string>& args) {
    if (args.size() != 2) {
        cout << "Error: Se requieren exactamente 2 argumentos 'x' e 'y'." << endl;
        return;
    }

    try {
        list<string>::const_iterator iter = args.begin();
        float dx = stof(*iter);
        ++iter;
        float dy = stof(*iter);

        entidad.mover(dx, dy);
    } catch (...) {
        cout << "Error: Los argumentos deben ser numericos y validos." << endl;
    }
}

class ComandoDamage {
    Entity& entidad;
    int usosRestantes;

public:
    ComandoDamage(Entity& e, int limiteDeUsos) : entidad(e), usosRestantes(limiteDeUsos) {}

    void operator()(const list<string>& args) {
        if (usosRestantes <= 0) {
            cout << "Error damage: Este comando se ha quedado sin usos.\n";
            return;
        }
        if (args.size() != 1) {
            cout << "Error damage: Se requiere exactamente 1 argumento.\n";
            return;
        }

        try {
            float cantidad = stof(args.front());
            entidad.recibirDano(cantidad);
            usosRestantes--;
            cout << "Usos restantes del comando damage: " << usosRestantes << endl;
        } catch (...) {
            cout << "Error damage: El argumento debe ser un numero.\n";
        }
    }
};


int main() {

    Entity jugador("Spider Man", 0.0f, 0.0f, 100);

    CommandCenter center(jugador);

    center.registrarComando("mover", bind(comandoMoverLibre, ref(jugador), placeholders::_1));

    ComandoDamage functorDanio(jugador, 3); // Límite de 3 usos
    center.registrarComando("danio", functorDanio);

    auto comandoCurarLambda = [&jugador](const list<string>& args) {
        if (args.size() != 1) {
            cout << "Error al curar: Se requiere 1 argumento.\n";
            return;
        }
        try {
            int cantidad = stoi(args.front());
            jugador.curar(cantidad);
        } catch (...) {
            cout << "Error al curar: El argumento debe ser un numero entero.\n";
        }
    };
    center.registrarComando("curar", comandoCurarLambda);

    center.registrarComando("status", [&jugador](const list<string>& args) {
        jugador.verEstado();
    });

    list<pair<string, list<string>>> macro1 = {
        {"curar", {"20"}},
        {"status", {}}
    };
    center.registerMacro("curar_y_ver", macro1);

    list<pair<string, list<string>>> macro2 = {
        {"danio", {"15.5"}},
        {"danio", {"10.0"}},
        {"status", {}}
    };
    center.registerMacro("ataque_doble", macro2);

    list<pair<string, list<string>>> macro3 = {
        {"mover", {"10", "10"}},
        {"mover", {"-5", "10"}},
        {"mover", {"10", "5"}}
    };
    center.registerMacro("combo_movimiento", macro3);

    cout << endl << "---Inicio --- " << endl << endl;

    cout << "Comandos individuales validos" << endl;
    center.ejecutar("mover", {"5.5", "3.2"});
    center.ejecutar("danio", {"25"});
    center.ejecutar("status", {});

    cout << "Probando errores" << endl;
    center.ejecutar("mover", {"10"});
    center.ejecutar("curar", {"pocion"});
    center.ejecutar("volar", {"10"});

    cout << endl << "Probando Macros" << endl;
    center.executeMacro("curar_y_ver");
    center.executeMacro("combo_movimiento");

    cout << endl << "Probando limite de usos del Functor en Macro" << endl;
    center.executeMacro("ataque_doble");
    center.ejecutar("danio", {"50"});

    cout << endl << "Probando eliminacion dinamica" << endl;
    center.eliminarComando("curar");
    center.ejecutar("curar", {"50"});

    center.mostrarHistorial();

    cout << endl << "Finalizando sistema" << endl;
    center.ejecutar("status", {});

    return 0;
}