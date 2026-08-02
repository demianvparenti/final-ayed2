#ifndef IGMESSAGE_HPP
#define IGMESSAGE_HPP
#include "iMessage.hpp"

class IGMessage : public iMessage
{
public:
    IGMessage();
    void sendMessage(const std::string &message) override;
};
#endif