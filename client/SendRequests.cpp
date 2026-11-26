#include "SendRequests.h"
#include <cstdlib>
#include <nlohmann/json.hpp>

static std::string serverUrl() {
    const char* u = std::getenv("BANK_SERVER_URL");
    return u ? u : "http://localhost:8000";
}

std::string SendRequests::post(const std::string& path, const std::string& jsonBody, int& status) {
    httplib::Client client(serverUrl());
    httplib::Headers headers;
    if (!token.empty()) headers.emplace("Authorization", "Bearer " + token);
    auto res = client.Post(path, headers, jsonBody, "application/json");
    if (!res) {
        status = 0;
        return "";
    }
    status = res->status;
    return res->body;
}

bool SendRequests::SendRegisterRequest(const std::string& username, const std::string& email,
    const std::string& password, const std::string& firstName, const std::string& lastName,
    const std::string& national_id, const std::string& phone_number, const std::string& Address,
    const std::string& date_of_birth) {
    nlohmann::json data;
    data["username"] = username;
    data["email"] = email;
    data["password"] = password;
    data["firstName"] = firstName;
    data["lastname"] = lastName;
    data["national_id"] = national_id;
    data["phone_number"] = phone_number;
    data["Address"] = Address;
    data["date_of_birth"] = date_of_birth;
    int status;
    post("/Register", data.dump(), status);
    return status == 200;
}

bool SendRequests::SendLoginAuthRequest(const std::string& username, const std::string& password) {
    nlohmann::json data;
    data["username"] = username;
    data["password"] = password;
    int status;
    std::string body = post("/Login_auth", data.dump(), status);
    if (status != 200) return false;
    auto result = nlohmann::json::parse(body, nullptr, false);
    if (result.is_discarded() || !result.contains("token")) return false;
    token = result["token"].get<std::string>();
    return true;
}

bool SendRequests::sendDeposit(int amount) {
    nlohmann::json data;
    data["amount"] = amount;
    int status;
    post("/Deposit", data.dump(), status);
    return status == 200;
}

bool SendRequests::sendWithDraw(int amount) {
    nlohmann::json data;
    data["amount"] = amount;
    int status;
    post("/WithDraw", data.dump(), status);
    return status == 200;
}

bool SendRequests::sendTransfer(const std::string& receiver_username, int amount) {
    nlohmann::json data;
    data["receiver_username"] = receiver_username;
    data["amount"] = amount;
    int status;
    post("/Transfer", data.dump(), status);
    return status == 200;
}

int SendRequests::sendGetBalance() {
    int status;
    std::string body = post("/Balance", "{}", status);
    if (status != 200) return -1;
    auto result = nlohmann::json::parse(body, nullptr, false);
    if (result.is_discarded() || !result.contains("balance")) return -1;
    return result["balance"].get<int>();
}

std::string SendRequests::sendGetTransactions() {
    int status;
    std::string body = post("/get_transactions", "{}", status);
    return status == 200 ? body : "Could not load transactions.";
}

bool SendRequests::sendUtilitiesReq(const std::string& utility_name, int price) {
    nlohmann::json data;
    data["utility_name"] = utility_name;
    data["price"] = price;
    int status;
    post("/utilities", data.dump(), status);
    return status == 200;
}
