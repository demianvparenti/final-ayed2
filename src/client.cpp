#include "../include/client.hpp"
#include <iostream>

Client::Client(int id, std::string name) : id(id), name(name) {}

Client::~Client() {}

int Client::getID()
{
    return id;
}
std::string Client::getName()
{
    return name;
}

Client Client::createClient()
{
    int id;
    std::string name;

    std::cout << "Ingrese el DNI del cliente: ";
    std::cin >> id;
    std::cout << "Ingrese el nombre del cliente: ";
    std::cin.ignore();
    std::getline(std::cin, name);

    return Client(id, name);
}

void Client::showAllClients(const std::vector<std::shared_ptr<Client>> &clients)
{
    for (const auto &client : clients)
    {
        if (client)
        {
            std::cout << "DNI:  " << client->getID() << " - Nombre: " << client->getName() << std::endl;
        }
    }
}