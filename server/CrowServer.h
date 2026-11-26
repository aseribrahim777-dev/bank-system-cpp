#pragma once
#include <crow.h>
#include <map>
#include <mutex>
#include <string>
#include "DBManager.h"

class CrowServer
{
private:
    DBManager db;
    crow::SimpleApp app;
    std::map<std::string, std::string> sessions;  // token -> username
    std::mutex sessionsMutex;

    // Returns the logged-in username for the request's "Authorization: Bearer <token>" header, or "".
    std::string authUser(const crow::request& req);

public:
    CrowServer();
    void run();
};
