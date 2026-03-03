#include <iostream>
#include <string>
#include <cstring>
#include <thread>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fstream>
#include <zlib.h>

std::string directory;

std::string gzip_compress(const std::string &data) {
    z_stream zs{};
    deflateInit2(&zs, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY);

    zs.next_in = (Bytef*)data.data();
    zs.avail_in = data.size();

    char outbuffer[32768];
    std::string outstring;

    int ret;

    do {
        zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
        zs.avail_out = sizeof(outbuffer);

        ret = deflate(&zs, Z_FINISH);
        outstring.append(outbuffer, sizeof(outbuffer) - zs.avail_out);

    } while (ret == Z_OK);

    deflateEnd(&zs);
    return outstring;
}

void handle_client(int client_fd) {

    while(true) {

        char buffer[4096];
        int bytes_received = recv(client_fd, buffer, sizeof(buffer), 0);

        if(bytes_received <= 0)
            break;

        std::string request(buffer, bytes_received);

        std::string request_line = request.substr(0, request.find("\r\n"));

        size_t first_space = request_line.find(" ");
        size_t second_space = request_line.find(" ", first_space + 1);

        std::string method = request_line.substr(0, first_space);
        std::string path = request_line.substr(first_space + 1, second_space - first_space - 1);

        bool gzip_supported = false;
        bool close_connection = false;

        size_t enc_pos = request.find("Accept-Encoding:");
        if(enc_pos != std::string::npos) {

          size_t end = request.find("\r\n", enc_pos);
          std::string enc_line = request.substr(enc_pos, end - enc_pos);

          if(enc_line.find("gzip") != std::string::npos)
            gzip_supported = true;
        }

        if(request.find("Connection: close") != std::string::npos)
            close_connection = true;

        std::string response;

        // ROOT
        if(path == "/" && method == "GET") {

            response = "HTTP/1.1 200 OK\r\n";

            if(close_connection)
                response += "Connection: close\r\n";

            response += "\r\n";

            send(client_fd, response.c_str(), response.size(), 0);
        }

        // ECHO
        else if(path.rfind("/echo/",0)==0 && method=="GET") {

            std::string echo = path.substr(6);
            std::string body = echo;

            if(gzip_supported) {
                body = gzip_compress(echo);

                response = "HTTP/1.1 200 OK\r\n";
                response += "Content-Encoding: gzip\r\n";
            }
            else
                response = "HTTP/1.1 200 OK\r\n";

            response += "Content-Type: text/plain\r\n";
            response += "Content-Length: " + std::to_string(body.size()) + "\r\n";

            if(close_connection)
                response += "Connection: close\r\n";

            response += "\r\n";

            send(client_fd,response.c_str(),response.size(),0);
            send(client_fd,body.data(),body.size(),0);
        }

        // USER AGENT
        else if(path == "/user-agent" && method=="GET") {

            std::string user_agent;

            size_t pos = request.find("User-Agent: ");
            if(pos!=std::string::npos) {

                size_t start = pos+12;
                size_t end = request.find("\r\n",start);

                user_agent = request.substr(start,end-start);
            }

            response = "HTTP/1.1 200 OK\r\n";
            response += "Content-Type: text/plain\r\n";
            response += "Content-Length: " + std::to_string(user_agent.size()) + "\r\n";

            if(close_connection)
                response += "Connection: close\r\n";

            response += "\r\n";
            response += user_agent;

            send(client_fd,response.c_str(),response.size(),0);
        }

        // FILES
        else if(path.rfind("/files/",0)==0) {

            std::string filename = path.substr(7);
            std::string fullpath = directory + filename;

            if(method=="GET") {

                std::ifstream file(fullpath,std::ios::binary);

                if(file.good()) {

                    std::string contents(
                        (std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>()
                    );

                    response = "HTTP/1.1 200 OK\r\n";
                    response += "Content-Type: application/octet-stream\r\n";
                    response += "Content-Length: " + std::to_string(contents.size()) + "\r\n";

                    if(close_connection)
                        response += "Connection: close\r\n";

                    response += "\r\n";

                    send(client_fd,response.c_str(),response.size(),0);
                    send(client_fd,contents.data(),contents.size(),0);
                }
                else {

                    response = "HTTP/1.1 404 Not Found\r\n\r\n";
                    send(client_fd,response.c_str(),response.size(),0);
                }
            }

            else if(method=="POST") {

                size_t body_start = request.find("\r\n\r\n")+4;
                std::string body = request.substr(body_start);

                std::ofstream file(fullpath,std::ios::binary);
                file << body;

                response = "HTTP/1.1 201 Created\r\n";

                if(close_connection)
                    response += "Connection: close\r\n";

                response += "\r\n";

                send(client_fd,response.c_str(),response.size(),0);
            }
        }

        else {

            response = "HTTP/1.1 404 Not Found\r\n\r\n";
            send(client_fd,response.c_str(),response.size(),0);
        }

        if(close_connection)
            break;
    }

    close(client_fd);
}

int main(int argc,char** argv) {

    for(int i=1;i<argc;i++)
        if(std::string(argv[i])=="--directory")
            directory = argv[i+1];

    int server_fd = socket(AF_INET,SOCK_STREAM,0);

    int reuse=1;
    setsockopt(server_fd,SOL_SOCKET,SO_REUSEADDR,&reuse,sizeof(reuse));

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(4221);

    bind(server_fd,(sockaddr*)&server_addr,sizeof(server_addr));

    listen(server_fd,5);

    while(true) {

        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);

        int client_fd = accept(server_fd,(sockaddr*)&client_addr,&client_len);

        std::thread(handle_client,client_fd).detach();
    }
}