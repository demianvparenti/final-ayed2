#ifndef MESSAGE_HPP
#define MESSAGE_HPP
#include <string>

class iMessage
{
protected:
    virtual ~iMessage() = default;
    virtual void sendMessage(const std::string &message) = 0;
};

#endif