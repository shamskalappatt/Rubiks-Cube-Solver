#include <iostream>
#include <httplib.h>
#include <nlohmann/json.hpp>
#include "solver.h"

using json = nlohmann::json;

int main()
{
    initializeSolver();
    httplib::Server server;

    server.Get("/", [](const httplib::Request&, httplib::Response& res)
    {
        res.set_content("Backend is running!", "text/plain");
    });

    server.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res)
    {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
    });

    server.Post("/solve",
    [](const httplib::Request& req,
    httplib::Response& res)
    {
        res.set_header("Access-Control-Allow-Origin", "*");

        json request = json::parse(req.body);

        State cube;

        for(int i = 0; i < 54; i++)
            cube[i] = request["cube"][i];

        std::vector<std::string> solution = solveCube(cube);

        json response;
        response["solution"] = solution;

        res.set_content(response.dump(), "application/json");
    });
    std::cout << "Server listening on http://localhost:8080\n";

    server.listen("localhost", 8080);
}