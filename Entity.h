//
// Created by rodri on 20/04/2026.
//

#ifndef TAREA3_ENTITY_H
#define TAREA3_ENTITY_H

#include <iostream>
#include <string>

using namespace std;

class Entity {

    string nombre;
    float x;
    float y;
    int vida;

public:
    Entity(string n, float x, float y, int vida): nombre(n), x(x), y(y), vida(vida) {}

    void mover(float dx, float dy) {
        x += dx;
        y += dy;
        cout << nombre << " se movio a la posicion (" << x << ", " << y << ").\n";
    }

    void curar(int cantidad) {
        vida += cantidad;
        cout << nombre << " fue curado. Vida actual: " << vida << ".\n";
    }

    void recibirDano(float cantidad) {
        vida -= cantidad;
        if (vida < 0) vida = 0;
        cout << nombre << " recibio dano. Vida actual: " << vida << ".\n";
    }

    void verEstado() const {
        cout << "Estado de " << nombre << endl << "Posicion: (" << x << ", " << y << ")" << endl << "Vida: " << vida << endl;
    }

    string verResumen() const {
        return "Posicion:(" + to_string(x) + "," + to_string(y) + ") Vida:" + to_string(vida);
    }
};


#endif //TAREA3_ENTITY_H