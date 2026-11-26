#include "CrowServer.h"
#include "Hash.h"
#include <cstdlib>
#include <iostream>

std::string CrowServer::authUser(const crow::request& req) {
    std::string header = req.get_header_value("Authorization");
    const std::string prefix = "Bearer ";
    if (header.compare(0, prefix.size(), prefix) != 0) return "";
    std::string token = header.substr(prefix.size());
    std::lock_guard<std::mutex> lock(sessionsMutex);
    auto it = sessions.find(token);
    return it == sessions.end() ? "" : it->second;
}

CrowServer::CrowServer() {
    const char* dbPath = std::getenv("BANK_DB_PATH");
    if (!db.OpenDB(dbPath ? dbPath : "bank_sys.db")) {
        std::cerr << "Could not open the database. Exiting." << std::endl;
        std::exit(1);
    }

    CROW_ROUTE(app, "/Register").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) return crow::response(400, "Invalid JSON");
        for (const char* key : {"username", "email", "password", "firstName", "lastname",
                                "national_id", "phone_number", "Address", "date_of_birth"})
            if (!body.has(key)) return crow::response(400, std::string("Missing field: ") + key);

        std::string username = body["username"].s();
        std::string password = body["password"].s();
        if (username.size() < 5 || password.size() < 5) return crow::response(400, "Username and password need at least 5 characters");

        int result = db.AddUser(username, body["email"].s(), password, body["firstName"].s(),
                                body["lastname"].s(), body["national_id"].s(), body["phone_number"].s(),
                                body["Address"].s(), body["date_of_birth"].s());
        if (result != 0) return crow::response(409, "Registration failed (username may already exist)");
        return crow::response(200, "Register");
    });

    CROW_ROUTE(app, "/Login_auth").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body || !body.has("username") || !body.has("password")) return crow::response(400, "Invalid request");
        std::string username = body["username"].s();
        if (!db.LoginAuthentication(username, body["password"].s())) return crow::response(401, "fail");

        std::string token = randomHex(32);
        {
            std::lock_guard<std::mutex> lock(sessionsMutex);
            sessions[token] = username;
        }
        crow::json::wvalue result;
        result["status"] = "success";
        result["token"] = token;
        return crow::response(result);
    });

    CROW_ROUTE(app, "/Deposit").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        std::string user = authUser(req);
        if (user.empty()) return crow::response(401, "Not logged in");
        auto body = crow::json::load(req.body);
        if (!body || !body.has("amount")) return crow::response(400, "Invalid request");
        if (!db.Deposit(user, static_cast<int>(body["amount"].i()))) return crow::response(400, "Deposit can't be done");
        return crow::response(200, "Deposit is done successfully");
    });

    CROW_ROUTE(app, "/WithDraw").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        std::string user = authUser(req);
        if (user.empty()) return crow::response(401, "Not logged in");
        auto body = crow::json::load(req.body);
        if (!body || !body.has("amount")) return crow::response(400, "Invalid request");
        if (!db.WithDraw(user, static_cast<int>(body["amount"].i()))) return crow::response(400, "Withdraw can't be done (check the amount and your balance)");
        return crow::response(200, "Withdraw done");
    });

    CROW_ROUTE(app, "/Transfer").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        std::string user = authUser(req);
        if (user.empty()) return crow::response(401, "Not logged in");
        auto body = crow::json::load(req.body);
        if (!body || !body.has("receiver_username") || !body.has("amount")) return crow::response(400, "Invalid request");
        bool ok = db.TransferCredits(user, body["receiver_username"].s(), static_cast<int>(body["amount"].i()));
        return ok ? crow::response(200, "success") : crow::response(400, "fail");
    });

    CROW_ROUTE(app, "/Balance").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        std::string user = authUser(req);
        if (user.empty()) return crow::response(401, "Not logged in");
        crow::json::wvalue result;
        result["balance"] = db.GetBalance(user);
        return crow::response(result);
    });

    CROW_ROUTE(app, "/get_transactions").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        std::string user = authUser(req);
        if (user.empty()) return crow::response(401, "Not logged in");
        crow::response res(db.GetTransactions(user).dump());
        res.set_header("Content-Type", "application/json");
        return res;
    });

    CROW_ROUTE(app, "/utilities").methods(crow::HTTPMethod::Post)([this](const crow::request& req) {
        std::string user = authUser(req);
        if (user.empty()) return crow::response(401, "Not logged in");
        auto body = crow::json::load(req.body);
        if (!body || !body.has("price") || !body.has("utility_name")) return crow::response(400, "Invalid request");
        if (!db.PayUtility(user, body["utility_name"].s(), static_cast<int>(body["price"].i()))) return crow::response(400, "Not enough balance or invalid price");
        return crow::response(200, "success");
    });
}

void CrowServer::run() {
    const char* bind = std::getenv("BANK_BIND_ADDR");
    app.bindaddr(bind ? bind : "127.0.0.1").port(8000).multithreaded().run();
}

int main() {
    CrowServer server;
    server.run();
}
