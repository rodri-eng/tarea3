//
// Created by rodri on 20/04/2026.
//

#ifndef TAREA3_COMMANDCENTER_H
#define TAREA3_COMMANDCENTER_H


#include <iostream>
#include <string>
#include <list>
#include <map>
#include <functional>
#include "Entity.h"

using namespace std;

using Command = function<void(const list<string>&)>;

class CommandCenter {

    Entity& entidad;
    map<string, Command> comandos;
    list<string> historial;
    map<string, list<pair<string, list<string>>>> mapMacros;

public:
    CommandCenter(Entity& entidad) : entidad(entidad) {}

    Entity& obtenerEntidad() {
        return entidad;
    }

    void registrarComando(const string& nombre, Command comando) {
        comandos[nombre] = comando;
    }

    void eliminarComando(const string& nombre) {
        map<string, Command>::iterator iter = comandos.find(nombre);
        if (iter != comandos.end()) {
            comandos.erase(iter);
            cout << "Comando '" << nombre << "' ha sido eliminado.\n";
        } else {
            cout << "Error: Comando '" << nombre << "' no se puede eliminar porque no existe.\n";
        }
    }

    void ejecutar(const string& nombre, const list<string>& args) {
        map<string, Command>::iterator iter = comandos.find(nombre);

        if (iter != comandos.end()) {
            string estadoAntes = entidad.verResumen();

            iter->second(args);

            string estadoDespues = entidad.verResumen();

            string registro = "Comando: " + nombre + "\n Antes:   [" + estadoAntes + "] \n Despues: [" + estadoDespues + "]\n";
            historial.push_back(registro);
        } else {
            cout << "Error: comando '" << nombre << "' no esta registrado en el sistema.\n";
        }
    }

    void mostrarHistorial() {
        cout << "\nHISTORIAl\n";
        for (list<string>::iterator iter = historial.begin(); iter != historial.end(); ++iter) {
            cout << "- " << *iter << "\n";
        }
        cout << endl;
    }

    void registerMacro(const string& name, const list<pair<string, list<string>>>& steps) {
        mapMacros[name] = steps;
    }

    void executeMacro(const string& name) {
        map<string, list<pair<string, list<string>>>>::iterator iterMacro = mapMacros.find(name);

        if (iterMacro != mapMacros.end()) {
            cout << endl << "Ejecutando Macro: " << name << endl;
            for (list<pair<string, list<string>>>::iterator iterPaso = iterMacro->second.begin();
                 iterPaso != iterMacro->second.end(); ++iterPaso) {
                    ejecutar(iterPaso->first, iterPaso->second);
                 }
            cout << "Fin de la ejecucion";
        } else {
            cout << "Error: La macro '" << name << "' no existe en el sistema.\n";
        }
    }
};


#endif //TAREA3_COMMANDCENTER_H