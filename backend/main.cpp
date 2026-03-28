#include "crow_all.h"
#include <iostream>

int main() {
    crow::SimpleApp app;

    // Ruta de prueba para verificar que el servidor vive
    CROW_ROUTE(app, "/")([](){
        return "Servidor de Entrenamiento Activo!";
    });

    // Ruta donde Angular enviará los datos del entrenamiento
    CROW_ROUTE(app, "/generar-plan").methods(crow::HTTPMethod::POST)([](const crow::request& req){
        auto x = crow::json::load(req.body);
        if (!x) return crow::response(400, "JSON Inválido");

        // Extraemos los datos que vienen de la App
        std::string deporte = x["deporte"].s();
        std::string objetivo = x["objetivo"].s();
        int meses = x["meses"].i();

        std::cout << "Recibida petición para: " << deporte << " con meta: " << objetivo << std::endl;

        // Aquí es donde más adelante conectaremos con la API de Gemini
        crow::json::wvalue response;
        response["status"] = "success";
        response["mensaje"] = "Plan para " + deporte + " recibido. Procesando con IA...";
        
        return crow::response(response);
    });

    std::cout << "Corriendo en http://localhost:8080" << std::endl;
    app.port(8080).multithreaded().run();
}