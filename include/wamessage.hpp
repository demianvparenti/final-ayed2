#ifndef WAMESSAGE_HPP
#define WAMESSAGE_HPP
#include "iMessage.hpp"

class WAMessage : public iMessage
{
public:
    WAMessage();
    void sendMessage(const std::string &message) override;
};
#endif