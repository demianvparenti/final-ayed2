#include "../include/wamessage.hpp"
#include <iostream>
using namespace std;

WAMessage::WAMessage() {}

void WAMessage::sendMessage(const std::string &message)
{
    cout << "[WhatsApp] " << message << endl;
}