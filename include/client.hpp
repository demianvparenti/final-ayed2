#ifndef CLIENT_HPP
#define CLIENT_HPP
#include <string>
#include <vector>
#include <memory>
using namespace std;

class Client
{
private:
    string name;
    int id;

public:
    Client(int id, string name);
    ~Client();
    int getID();
    string getName();
    static Client createClient();
    void showAllClients(const std::vector<std::shared_ptr<Client>> &clients);
};

#endif