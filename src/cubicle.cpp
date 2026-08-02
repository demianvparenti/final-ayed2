#include "../include/cubicle.hpp"
#include <iostream>

Cubicle::Cubicle(int id, bool isAvailable) : id(id), isAvailable(isAvailable) {}

Cubicle::~Cubicle() {}

int Cubicle::nextId = 3;

bool Cubicle::getAvailability()
{
    return isAvailable;
}

void Cubicle::changeAvailability()
{
    isAvailable = !isAvailable;
}

int Cubicle::getId()
{
    return id;
}

Cubicle Cubicle::createCubicle()
{
    bool isAvailable = true;
    int newId = nextId++;
    std::cout << "Cubiculo creado con ID: " << newId << " y disponibilidad: " << (isAvailable ? "Disponible" : "No disponible") << std::endl;
    return Cubicle(newId, isAvailable);
}

void Cubicle::showAllCubicles(const std::vector<std::shared_ptr<Cubicle>> &cubicles)
{
    for (const auto &cubicle : cubicles)
    {
        if (cubicle)
        {
            std::cout << "Cubiculo " << cubicle->getId() << ": "
                      << (cubicle->getAvailability() ? "Disponible" : "No disponible") << std::endl;
        }
    }
}