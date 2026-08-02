#include "../include/contract.hpp"
#include "../include/igmessage.hpp"
#include "../include/fbmessage.hpp"
#include "../include/wamessage.hpp"
#include <algorithm>
#include <iostream>
#include <memory>
using namespace std;

int Contract::nextId = 2;

Contract::Contract(int id, const std::shared_ptr<Client> &CliID, const std::vector<std::shared_ptr<Cubicle>> &cubicles, std::string expirationDate, std::shared_ptr<iMessage> message)
    : id(id), client(CliID), cubicles(cubicles), expirationDate(expirationDate), message(message)
{
}

Contract::~Contract() {}

std::shared_ptr<Contract> Contract::getContract()
{
    return shared_from_this();
}

void Contract::notifyClient()
{
    if (message != nullptr)
    {
        message->sendMessage("El alquiler vence pronto. Recordatorio del contrato.");
    }
}

std::shared_ptr<Contract> Contract::createContract(const std::vector<std::shared_ptr<Client>> &clients,
                                                   const std::vector<std::shared_ptr<Cubicle>> &cubicles)
{
    int idin, platform, newId = nextId++;
    std::string expirationDateInput;
    std::shared_ptr<Client> selectedClient = nullptr;
    std::vector<std::shared_ptr<Cubicle>> selectedCubicles;
    std::shared_ptr<iMessage> selectedMessage = nullptr;

    cout << "Ingrese su DNI: ";
    cin >> idin;

    for (const auto &client : clients)
    {
        if (client != nullptr && client->getID() == idin)
        {
            selectedClient = client;
            break;
        }
    }

    if (selectedClient == nullptr)
    {
        cout << "El DNI ingresado no corresponde a ningún cliente registrado." << endl;
        return nullptr;
    }

    cout << "Ingrese la fecha de vencimiento del contrato (DD/MM/YYYY): ";
    cin >> expirationDateInput;

    cout << "Seleccione los cubiculos que desea alquilar (ingrese 0 para terminar):" << endl;
    while (true)
    {
        int cubicleId;
        cout << "Cubiculo: ";
        cin >> cubicleId;

        if (cubicleId == 0)
        {
            break;
        }

        std::shared_ptr<Cubicle> selectedCubicle = nullptr;
        for (const auto &cubicle : cubicles)
        {
            if (cubicle != nullptr && cubicle->getId() == cubicleId)
            {
                selectedCubicle = cubicle;
                break;
            }
        }

        if (selectedCubicle == nullptr)
        {
            cout << "El cubiculo seleccionado no existe." << endl;
            continue;
        }

        if (!selectedCubicle->getAvailability())
        {
            cout << "El cubiculo seleccionado no esta disponible." << endl;
            continue;
        }

        selectedCubicle->changeAvailability();
        selectedCubicles.push_back(selectedCubicle);
        cout << "El cubiculo ha sido alquilado exitosamente." << endl;
    }

    if (selectedCubicles.empty())
    {
        cout << "Debe alquilar al menos un cubiculo." << endl;
        return nullptr;
    }

    cout << "Que plataforma desea utilizar para enviar un mensaje recordatorio del vencimiento?" << endl
         << "1. WhatsApp" << endl
         << "2. Facebook" << endl
         << "3. Instagram" << endl
         << "Ingrese el numero de la plataforma: ";
    cin >> platform;

    switch (platform)
    {
    case 1:
        selectedMessage = std::make_shared<WAMessage>();
        break;
    case 2:
        selectedMessage = std::make_shared<FBMessage>();
        break;
    case 3:
        selectedMessage = std::make_shared<IGMessage>();
        break;
    default:
        cout << "Opcion invalida." << endl;
        return nullptr;
    }

    auto contract = std::make_shared<Contract>(newId, selectedClient, selectedCubicles, expirationDateInput, selectedMessage);
    contract->notifyClient();
    return contract;
}

int Contract::getId() const
{
    return id;
}

const std::shared_ptr<Client> &Contract::getClient() const
{
    return client;
}

const std::vector<std::shared_ptr<Cubicle>> &Contract::getCubicles() const
{
    return cubicles;
}

const std::string &Contract::getExpirationDate() const
{
    return expirationDate;
}

void Contract::showAllContracts(const std::vector<std::shared_ptr<Contract>> &contracts)
{
    if (contracts.empty())
    {
        cout << "No hay contratos creados aun." << endl;
        return;
    }

    std::vector<std::shared_ptr<Contract>> sortedContracts = contracts;
    std::sort(sortedContracts.begin(), sortedContracts.end(), [](const std::shared_ptr<Contract> &a, const std::shared_ptr<Contract> &b)
              { return a && b && a->getId() < b->getId(); });

    for (const auto &contract : sortedContracts)
    {
        if (contract == nullptr)
        {
            continue;
        }

        cout << "ID del contrato: " << contract->getId() << endl;
        cout << "Cliente: " << contract->getClient()->getName() << " (DNI: " << contract->getClient()->getID() << ")" << endl;
        cout << "Cubiculos alquilados:" << endl;
        for (const auto &rentedCubicle : contract->getCubicles())
        {
            if (rentedCubicle != nullptr)
            {
                cout << "- Cubiculo " << rentedCubicle->getId() << endl;
            }
        }
        cout << "Fecha de vencimiento: " << contract->getExpirationDate() << endl;
        cout << "--------------------------------" << endl;
    }
}