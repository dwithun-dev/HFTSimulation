#include "server.hh"
#include <netinet/in.h>
#include <print>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

auto server::Server::start() -> void {
  int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(this->PORT_);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  if (bind(serverSocket, (struct sockaddr *)&serverAddress,
           sizeof(serverAddress)) < 0) {
    throw std::invalid_argument("Error Connecting to client!");
  }
  std::println("Server is listening on port {}...", this->PORT_);
  listen(serverSocket, 5);
  int clientSocket = accept(serverSocket, nullptr, nullptr);

  client_connections_.push_back(clientSocket);

  char buffer[1024] = {0};
  recv(clientSocket, buffer, sizeof(buffer), 0);

  std::println("Message from client: {}", buffer);
  close(serverSocket);
  return;
}
