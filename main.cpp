#include <iostream>
#include <memory>
#include <vector>
using namespace std;
#include "include/client.hpp"
#include "include/cubicle.hpp"
#include "include/contract.hpp"
#include "include/iMessage.hpp"

int main()
{
    auto client1 = make_shared<Client>(40666207, "Demian Valentino Parenti");
    auto client2 = make_shared<Client>(58666207, "Lucifer Parenti");
    auto cubicle1 = make_shared<Cubicle>(1, true);
    auto cubicle2 = make_shared<Cubicle>(2, false);
    auto contract1 = make_shared<Contract>(1, client1, vector<shared_ptr<Cubicle>>{cubicle2}, "31/12/2026");
    vector<shared_ptr<Client>> clients{client1, client2};
    vector<shared_ptr<Cubicle>> cubicles{cubicle1, cubicle2};
    vector<shared_ptr<Contract>> contracts{contract1};

    int option;
    do
    {
        cout << "Bienvenido al sistema BIGOTec" << endl;
        cout << "1. Listar cubiculos" << endl;
        cout << "2. Cargar cubiculo" << endl;
        cout << "3. Listar clientes" << endl;
        cout << "4. Cargar cliente" << endl;
        cout << "5. Listar contratos" << endl;
        cout << "6. Crear contrato" << endl;
        cout << "7. Salir" << endl;
        cout << "Seleccione una opcion:";
        cin >> option;
        switch (option)
        {
        case 1:
            cubicle1->showAllCubicles(cubicles);
            break;
        case 2:
            cubicles.push_back(make_shared<Cubicle>(Cubicle::createCubicle()));
            break;
        case 3:
            client1->showAllClients(clients);
            break;
        case 4:
            clients.push_back(make_shared<Client>(Client::createClient()));
            break;
        case 5:
            Contract::showAllContracts(contracts);
            break;
        case 6:
        {
            auto newContract = Contract::createContract(clients, cubicles);
            if (newContract != nullptr)
            {
                contracts.push_back(newContract);
            }
        }
        break;
        }
    } while (option != 7);

    return 0;
}