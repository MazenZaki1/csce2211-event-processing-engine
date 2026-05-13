#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#include "EventApiController.h"

namespace {

EventApiController g_controller;

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\n' || s[start] == '\r')) {
        start++;
    }
    std::size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\n' || s[end - 1] == '\r')) {
        end--;
    }
    return s.substr(start, end - start);
}

std::string httpResponse(int statusCode, const std::string& statusText,
                         const std::string& body, const std::string& contentType = "application/json") {
    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
    response << "Content-Type: " << contentType << "\r\n";
    response << "Access-Control-Allow-Origin: *\r\n";
    response << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
    response << "Access-Control-Allow-Headers: Content-Type\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Connection: close\r\n\r\n";
    response << body;
    return response.str();
}

bool parseHttpRequest(const std::string& raw, std::string& method, std::string& path,
                      std::string& body, int& contentLength) {
    std::size_t headerEnd = raw.find("\r\n\r\n");
    if (headerEnd == std::string::npos) {
        return false;
    }

    std::string headerPart = raw.substr(0, headerEnd);
    body = raw.substr(headerEnd + 4);

    std::istringstream headerStream(headerPart);
    std::string startLine;
    if (!std::getline(headerStream, startLine)) {
        return false;
    }

    if (!startLine.empty() && startLine[startLine.size() - 1] == '\r') {
        startLine.pop_back();
    }

    std::istringstream startLineStream(startLine);
    std::string httpVersion;
    startLineStream >> method >> path >> httpVersion;
    if (method.empty() || path.empty()) {
        return false;
    }

    contentLength = 0;
    std::string line;
    while (std::getline(headerStream, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.pop_back();
        }
        std::size_t colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }
        std::string key = toUpperCopy(trim(line.substr(0, colon)));
        std::string value = trim(line.substr(colon + 1));
        if (key == "CONTENT-LENGTH") {
            try {
                contentLength = std::stoi(value);
            } catch (...) {
                contentLength = 0;
            }
        }
    }

    return static_cast<int>(body.size()) >= contentLength;
}

}  // namespace

int main() {
    const int port = 8080;

    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        std::cerr << "Failed to create socket: " << std::strerror(errno) << "\n";
        return 1;
    }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address;
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(serverFd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::cerr << "Bind failed: " << std::strerror(errno) << "\n";
        close(serverFd);
        return 1;
    }

    if (listen(serverFd, 16) < 0) {
        std::cerr << "Listen failed: " << std::strerror(errno) << "\n";
        close(serverFd);
        return 1;
    }

    std::cout << "Event backend listening on http://localhost:" << port << "\n";

    while (true) {
        sockaddr_in clientAddress;
        socklen_t clientLen = sizeof(clientAddress);
        int clientFd = accept(serverFd, reinterpret_cast<sockaddr*>(&clientAddress), &clientLen);
        if (clientFd < 0) {
            continue;
        }

        std::string request;
        char buffer[4096];
        int contentLength = 0;
        bool parsed = false;

        while (true) {
            ssize_t bytesRead = recv(clientFd, buffer, sizeof(buffer), 0);
            if (bytesRead <= 0) {
                break;
            }
            request.append(buffer, static_cast<std::size_t>(bytesRead));

            std::string method;
            std::string path;
            std::string body;
            if (parseHttpRequest(request, method, path, body, contentLength)) {
                parsed = true;
                break;
            }
        }

        std::string response;
        if (!parsed) {
            response = httpResponse(400, "Bad Request", "{\"error\":\"Malformed HTTP request\"}");
        } else {
            std::string method;
            std::string path;
            std::string body;
            int ignoredContentLength = 0;
            parseHttpRequest(request, method, path, body, ignoredContentLength);
            HttpResult result = g_controller.handle(method, path, body);
            response = httpResponse(result.statusCode, result.statusText, result.body,
                                    result.statusCode == 204 ? "text/plain" : "application/json");
        }

        send(clientFd, response.c_str(), response.size(), 0);
        close(clientFd);
    }

    close(serverFd);
    return 0;
}
