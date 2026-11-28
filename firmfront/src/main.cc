#include "server.hh"
#include "utils.hh"
#include <memory>
int main() {
  auto svr = std::make_unique<server::Server>("0.0.0.0", 8080);
  svr->start();
  return 0;
}
