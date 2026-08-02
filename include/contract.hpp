#ifndef CONTRACT_HPP
#define CONTRACT_HPP
#include <memory>
#include <string>
#include <vector>
#include "client.hpp"
#include "cubicle.hpp"
#include "iMessage.hpp"

class Contract : public std::enable_shared_from_this<Contract>
{
private:
    int id;
    std::shared_ptr<Client> client;
    std::vector<std::shared_ptr<Cubicle>> cubicles;
    std::string expirationDate;
    std::shared_ptr<iMessage> message;
    static int nextId;

public:
    Contract(int id, const std::shared_ptr<Client> &CliID, const std::vector<std::shared_ptr<Cubicle>> &cubicles, std::string expirationDate, std::shared_ptr<iMessage> message = nullptr);
    ~Contract();
    std::shared_ptr<Contract> getContract();
    int getId() const;
    const std::shared_ptr<Client> &getClient() const;
    const std::vector<std::shared_ptr<Cubicle>> &getCubicles() const;
    const std::string &getExpirationDate() const;
    void notifyClient();
    static std::shared_ptr<Contract> createContract(const std::vector<std::shared_ptr<Client>> &clients,
                                                    const std::vector<std::shared_ptr<Cubicle>> &cubicles);
    static void showAllContracts(const std::vector<std::shared_ptr<Contract>> &contracts);
};
#endif