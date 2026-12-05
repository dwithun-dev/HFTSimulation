#include <memory>
#include "server/server.hh"
int main() {
  auto server = std::make_unique<server::Server>("", 8080);
  server->start();
}