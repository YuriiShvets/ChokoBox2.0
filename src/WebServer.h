#ifndef WebServer_h
#define WebServer_h
#pragma once

#include "Platform/Platform.h"
#include "Logger/Logger.h"

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WiFiMulti.h>
#include <ESP8266mDNS.h>
#include <ESP8266WebServer.h>
#include <stdexcept>
#include <LittleFS.h>
#include <ArduinoJson.h>

using namespace std;

//	Logger must be initialized externaly
//  Wi-Fi must be initialized externaly

class WebServer
{
private:
    ESP8266WiFiMulti wifiMulti; // Create an instance of the ESP8266WiFiMulti class, called 'wifiMulti'

    ESP8266WebServer server; // A webserver object that listens for HTTP request on port 80

    Platform *platform = NULL;

    FiloLogBuffer *memoryLogs = NULL;

    // Reusable helper function to open and stream any file from LittleFS
    void sendFile(String path, String contentType)
    {
        if (LittleFS.exists(path))
        {
            File file = LittleFS.open(path, "r");
            server.streamFile(file, contentType);
            file.close();
        }
        else
        {
            LOG(LogLevel::ERROR) << "File " << path << "not found";
            server.send(404, "text/plain", "404: File Not Found");
        }
    }

    void handleGiveTheChocolate()
    { // If a POST request is made to URI /give_the-chocolate

        try
        {
            LOG(LogLevel::INFO) << "Giving the chokolate...";
            LOG(LogLevel::INFO) << "Opening the platform...";
            platform->open();
            LOG(LogLevel::INFO) << "Platform opened.";
            LOG(LogLevel::INFO) << "Closing the platform...";
            platform->close();
            LOG(LogLevel::INFO) << "Platform closed.";
            LOG(LogLevel::INFO) << "Platform closed.";
        }
        catch (runtime_error &e)
        {
            LOG(LogLevel::ERROR) << e.what();
        }
        server.sendHeader("Location", "/"); // Add a header to respond with a new location for the browser
        server.send(303);                   // Send it back to the browser with an HTTP status 303 (See Other) to redirect
    }

    void handleGetLogs()
    {
        JsonDocument doc;

        // Create a root JSON array: [ {...}, {...} ]
        JsonArray array = doc.to<JsonArray>();

        for (const String &entry : memoryLogs->entries())
        {
            array.add(entry);
        }

        // Serialize JSON into a String and send it
        String jsonResponse;
        serializeJson(doc, jsonResponse);

        server.send(200, "application/json", jsonResponse);
    }

    void handleNotFound()
    {
        LOG(LogLevel::WARN) << "Page not found";
        server.send(404, "text/plain", "404: Not found"); // Send HTTP status 404 (Not Found) when there's no handler for the URI in the request
    }

public:
    WebServer(Platform *platform, FiloLogBuffer *memoryLogs) : server(80), platform(platform), memoryLogs(memoryLogs)
    {
        if (wifiMulti.run() != WL_CONNECTED)
        { // Wait for Wi-Fi to connect
            LOG(LogLevel::WARN) << "Web interface is not available!";
            return;
        }

        // Initialize LittleFS
        if (!LittleFS.begin())
        {
            LOG(LogLevel::ERROR) << "LittleFS mount failed!";
            return;
        }
        LOG(LogLevel::INFO) << "LittleFS mounted successfully.";

        if (MDNS.begin("esp8266"))
        { // Start the mDNS responder for esp8266.local
            LOG(LogLevel::INFO) << "mDNS responder started";
        }
        else
        {
            LOG(LogLevel::INFO) << "Error setting up MDNS responder!";
        }

        server.on("/", HTTP_GET, [this]()
                  { this->sendFile("/index.html", "text/html"); });
        server.on("/script.js", HTTP_GET, [this]()
                  { this->sendFile("/script.js", "application/javascript"); });
        server.on("/style.css", HTTP_GET, [this]()
                  { this->sendFile("/style.css", "text/css"); });
        // Automatically serve index.html at "/" and all other files in /data
        //  server.serveStatic("/", LittleFS, "/"); //  TODO delete this.
        server.on("/give_the_chocolate", HTTP_POST, [this]()
                  { this->handleGiveTheChocolate(); }); // Call the 'handleGiveTheChocolate' function when a POST request is made to URI "/give_the-chocolate"
        // server.on("/open_the_platform", HTTP_GET, [this]()
        //           { this->handleOpenThePlatform(); }); // Call the 'handleOpenThePlatform' function when a POST request is made to URI "/open_the_platform" //  TODO delete this.
        // server.on("/close_the_platform", HTTP_GET, [this]()
        //           { this->handleCloseThePlatform(); }); // Call the 'handleCloseThePlatform' function when a POST request is made to URI "/close_the_platform"  //  TODO delete this.
        server.on("/api/logs", HTTP_GET, [this]()
                  { this->handleGetLogs(); });
        server.onNotFound([this]()
                          { this->handleNotFound(); }); // When a client requests an unknown URI (i.e. something other than "/"), call function "handleNotFound"

        server.begin(); // Actually start the server
        LOG(LogLevel::INFO) << "HTTP server started";
    }

    void update()
    {
        server.handleClient(); // Listen for HTTP requests from clients
    }
};

#endif