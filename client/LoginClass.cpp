#include "LoginClass.h"
#include <iostream>




std::string L_C::setUserName(std::string user_name) {
    if (user_name.empty()) return "Username cannot be empty.";
    if (user_name.length() < 5) return "Username must be at least 5 characters.";
    this->user_name = user_name;
    return "Username set successfully.";
}


std::string L_C::setPassword(std::string Password) {
    if (Password.empty()) return "Password cannot be empty.";
    if (Password.length() < 5) return "Password must be at least 5 characters.";
    this->Password = Password;
    return "Password set successfully.";
}



   
