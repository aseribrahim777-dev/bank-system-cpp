#pragma once
#include <httplib.h>
#include <string>

class SendRequests {
private:
    std::string token;  // session token returned by the server on login

    // Sends a JSON POST. Returns the response body and sets status (0 if the server is unreachable).
    std::string post(const std::string& path, const std::string& jsonBody, int& status);

public:
    bool SendRegisterRequest(const std::string& username,
        const std::string& email,
        const std::string& password,
        const std::string& firstName,
        const std::string& lastName,
        const std::string& national_id,
        const std::string& phone_number,
        const std::string& Address,
        const std::string& date_of_birth);

    bool SendLoginAuthRequest(const std::string& username, const std::string& password);
    bool sendTransfer(const std::string& receiver_username, int amount);
    bool sendDeposit(int amount);
    bool sendWithDraw(int amount);
    int sendGetBalance();  // -1 on error
    std::string sendGetTransactions();
    bool sendUtilitiesReq(const std::string& utility_name, int price);
};
