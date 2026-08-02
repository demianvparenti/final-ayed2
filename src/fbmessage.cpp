#include "../include/fbmessage.hpp"
#include <iostream>
using namespace std;

FBMessage::FBMessage() {}

void FBMessage::sendMessage(const std::string &message)
{
    cout << "[Facebook] " << message << endl;
}