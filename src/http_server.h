#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <mutex>
#include <string>

#include "httplib.h"

class HttpServer {
    public:
        HttpServer(int port);
        
        void UpdateBody(std::string body);

        void Run();
        void Stop();

    private:
        int port_;
        httplib::Server srv_;
        mutable std::mutex mtx_;
        std::string body_;
};

#endif
