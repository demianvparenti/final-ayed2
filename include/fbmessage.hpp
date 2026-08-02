#ifndef FBMESSAGE_HPP
#define FBMESSAGE_HPP
#include "iMessage.hpp"

class FBMessage : public iMessage
{
public:
    FBMessage();
    void sendMessage(const std::string &message) override;
};
#endif