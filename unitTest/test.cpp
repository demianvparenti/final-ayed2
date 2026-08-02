#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <sstream>

#include "include/client.hpp"
#include "include/cubicle.hpp"
#include "include/contract.hpp"
#include "include/iMessage.hpp"
#include "include/wamessage.hpp"
#include "include/fbmessage.hpp"
#include "include/igmessage.hpp"

// ============================================================
// BASE TEST FIXTURE
// ============================================================

class Test : public ::testing::Test
{
protected:
    std::shared_ptr<Client> client1;
    std::shared_ptr<Client> client2;
    std::shared_ptr<Cubicle> cubicle1;
    std::shared_ptr<Cubicle> cubicle2;

    std::vector<std::shared_ptr<Client>> clients;
    std::vector<std::shared_ptr<Cubicle>> cubicles;

    void SetUp() override
    {
        // Shared test entities created once per test execution
        client1 = std::make_shared<Client>(40666207, "Demian Parenti");
        client2 = std::make_shared<Client>(101, "Client A");

        cubicle1 = std::make_shared<Cubicle>(1, true);
        cubicle2 = std::make_shared<Cubicle>(2, true);

        clients = {client1, client2};
        cubicles = {cubicle1, cubicle2};
    }
};

// ============================================================
// UNIT TESTS - CLIENT & CUBICLE MODEL
// ============================================================

TEST_F(Test, ClientCreationAndGetters)
{
    EXPECT_EQ(client1->getID(), 40666207);
    EXPECT_EQ(client1->getName(), "Demian Parenti");
}

TEST_F(Test, CubicleAvailabilityToggle)
{
    EXPECT_TRUE(cubicle1->getAvailability());
    EXPECT_EQ(cubicle1->getId(), 1);

    cubicle1->changeAvailability();
    EXPECT_FALSE(cubicle1->getAvailability());
}

// ============================================================
// UNIT TESTS - CONTRACT MODEL
// ============================================================

TEST_F(Test, ContractCreationAndGetters)
{
    auto message = std::make_shared<WAMessage>();
    Contract contract(1, client1, cubicles, "31/12/2026", message);

    EXPECT_EQ(contract.getId(), 1);
    EXPECT_EQ(contract.getClient()->getName(), "Demian Parenti");
    EXPECT_EQ(contract.getExpirationDate(), "31/12/2026");
    EXPECT_EQ(contract.getCubicles().size(), 2);
}

TEST_F(Test, NotifyClientDoesNotThrow)
{
    auto message = std::make_shared<WAMessage>();
    Contract contract(1, client1, cubicles, "31/12/2026", message);

    EXPECT_NO_THROW(contract.notifyClient());
}

// ============================================================
// UNIT TESTS - MESSAGING (POLYMORPHISM)
// ============================================================

TEST(MessageTest, PolymorphicInstantiation)
{
    std::shared_ptr<iMessage> wa = std::make_shared<WAMessage>();
    std::shared_ptr<iMessage> fb = std::make_shared<FBMessage>();
    std::shared_ptr<iMessage> ig = std::make_shared<IGMessage>();

    EXPECT_NE(std::dynamic_pointer_cast<WAMessage>(wa), nullptr);
    EXPECT_NE(std::dynamic_pointer_cast<FBMessage>(fb), nullptr);
    EXPECT_NE(std::dynamic_pointer_cast<IGMessage>(ig), nullptr);
}

TEST(MessageTest, SendMessageDoesNotThrow)
{
    std::vector<std::shared_ptr<iMessage>> messengers = {
        std::make_shared<WAMessage>(),
        std::make_shared<FBMessage>(),
        std::make_shared<IGMessage>()};

    for (const auto &msg : messengers)
    {
        EXPECT_NO_THROW(msg->sendMessage("Test message"));
    }
}

// ============================================================
// TDD CYCLE - INTERACTIVE CONTRACT CREATION
// ============================================================

// TDD CYCLE 1: Successful interactive contract creation using shared clients & cubicles
TEST_F(Test, CreateContractSuccessfulFlow)
{
    // Console input: DNI (40666207) -> Expiration Date -> Cubicle (1) -> Terminate Cubicles (0) -> Platform WhatsApp (1)
    std::string input = "40666207\n01/01/2027\n1\n0\n1\n";
    std::istringstream cinSimulation(input);

    std::streambuf *originalCin = std::cin.rdbuf(cinSimulation.rdbuf());
    auto contract = Contract::createContract(clients, cubicles);
    std::cin.rdbuf(originalCin);

    ASSERT_NE(contract, nullptr);
    EXPECT_EQ(contract->getClient()->getID(), 40666207);
    EXPECT_EQ(contract->getExpirationDate(), "01/01/2027");
    EXPECT_EQ(contract->getCubicles().size(), 1);
    EXPECT_FALSE(cubicle1->getAvailability()); // Cubicle 1 was rented, availability becomes false
}

// TDD CYCLE 1: Failure when client does not exist
TEST_F(Test, CreateContractNonExistentClientReturnsNull)
{
    // Non-existent DNI (999)
    std::string input = "999\n";
    std::istringstream cinSimulation(input);

    std::streambuf *originalCin = std::cin.rdbuf(cinSimulation.rdbuf());
    auto contract = Contract::createContract(clients, cubicles);
    std::cin.rdbuf(originalCin);

    EXPECT_EQ(contract, nullptr);
}

// TDD CYCLE 2: Attempting to rent an occupied cubicle
TEST_F(Test, RentOccupiedCubicle)
{
    cubicle1->changeAvailability();

    // DNI (40666207) -> Date -> Try occupied (1) -> Try available (2) -> Terminate (0) -> Platform IG (3)
    std::string input = "40666207\n31/12/2026\n1\n2\n0\n3\n";
    std::istringstream cinSimulation(input);

    std::streambuf *originalCin = std::cin.rdbuf(cinSimulation.rdbuf());
    auto contract = Contract::createContract(clients, cubicles);
    std::cin.rdbuf(originalCin);

    ASSERT_NE(contract, nullptr);
    EXPECT_EQ(contract->getCubicles().size(), 1);
    EXPECT_EQ(contract->getCubicles()[0]->getId(), 2);
}

// ============================================================
// GOOGLE TEST RUNNER MAIN
// ============================================================

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}