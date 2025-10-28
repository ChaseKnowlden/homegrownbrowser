#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <string>
#include <map>

class NetworkManager {
public:
    NetworkManager();
    ~NetworkManager();
    
    bool initialize();
    std::string fetchUrl(const std::string& url);
    
    // HTTP methods
    std::string get(const std::string& url);
    std::string post(const std::string& url, const std::string& data);
    
    // Cache management
    void setCacheEnabled(bool enabled);
    void clearCache();
    
private:
    struct HttpResponse {
        int statusCode;
        std::map<std::string, std::string> headers;
        std::string body;
    };
    
    HttpResponse makeRequest(const std::string& url, const std::string& method);
    std::string parseUrl(const std::string& url);
    
    bool cacheEnabled_;
    std::map<std::string, std::string> cache_;
};

#endif // NETWORK_MANAGER_H
