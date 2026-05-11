#include "http_server.h"

#include <utility>

HttpServer::HttpServer(int port) : port_(port) {
    srv_.Get("/media_files", [this](const httplib::Request&, httplib::Response& res) {
        std::string snapshot;
        {
            std::lock_guard<std::mutex> lock(mtx_);
            snapshot = body_;
        }
        res.set_content(snapshot, "application/json");
    });
}

void HttpServer::UpdateBody(std::string body) {
    std::lock_guard<std::mutex> lock(mtx_);
    body_ = std::move(body);
}

void HttpServer::Run() {
    srv_.listen("localhost", port_);
}

void HttpServer::Stop() {
    srv_.stop();
}
